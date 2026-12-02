#!/usr/bin/env python3
"""Cloud sync of the authenticated user's Accepted HackerRank submissions.

The repository tree is the idempotency ledger. Each submission ID maps to one
source file, and the file plus compact run metadata are committed atomically.
Missing source or metadata is never marked complete, so a later run can retry.
"""
from __future__ import annotations

import json
import os
import re
import sys
import time
from datetime import datetime, timezone
from typing import Any
from urllib.error import HTTPError, URLError
from urllib.parse import quote, urlencode
from urllib.request import Request, urlopen

from github import Auth, Github, GithubException, InputGitTreeElement
from github.InputGitAuthor import InputGitAuthor

BASE = "https://www.hackerrank.com"
USER_AGENT = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/124.0.0.0 Safari/537.36"
HR_USERNAME = os.getenv("HR_USERNAME", "").strip()
HR_COOKIE = os.getenv("HR_COOKIE", "").strip()
GITHUB_TOKEN = os.getenv("GITHUB_TOKEN", "").strip()
GITHUB_REPOSITORY = os.getenv("GITHUB_REPOSITORY", "").strip()
DRY_RUN = os.getenv("HR_DRY_RUN", "true").strip().lower() in {"1", "true", "yes", "on"}

PLATFORM_DIR = "platforms/hackerrank"
STATE_PATH = "metadata/hackerrank-sync.json"
PAGE_SIZE = 100
SUBMISSION_PAGE_SIZE = 10
MAX_PAGES_PER_ENDPOINT = 1000
API_MIN_INTERVAL_SECONDS = 1.25
GITHUB_MUTATION_INTERVAL_SECONDS = 7.3
GITHUB_TRANSIENT_STATUSES = {408, 425, 500, 502, 503, 504}
GITHUB_AUTHOR_NAME = "RealThanhNguyxnn"
GITHUB_AUTHOR_EMAIL = "274720769+RealThanhNguyxn@users.noreply.github.com"
GITHUB_COMMITTER_NAME = "github-actions[bot]"
GITHUB_COMMITTER_EMAIL = "41898282+github-actions[bot]@users.noreply.github.com"

_last_api_request_started = 0.0
_last_github_mutation_at = 0.0


class HackerRankError(RuntimeError):
    """An upstream response or account invariant cannot be trusted."""


def validate_config() -> None:
    required = {
        "HR_USERNAME": HR_USERNAME,
        "HR_COOKIE": HR_COOKIE,
        "GITHUB_TOKEN": GITHUB_TOKEN,
        "GITHUB_REPOSITORY": GITHUB_REPOSITORY,
    }
    missing = [name for name, value in required.items() if not value]
    if missing:
        raise RuntimeError(
            "Missing configuration: " + ", ".join(missing)
            + ". See docs/SYNC_SETUP.md."
        )


def sleep_for_api_slot() -> None:
    global _last_api_request_started
    delay = API_MIN_INTERVAL_SECONDS - (
        time.monotonic() - _last_api_request_started
    )
    if delay > 0:
        time.sleep(delay)
    _last_api_request_started = time.monotonic()


_COOKIE_NAME_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_.-]{0,40}$")


def normalize_cookie_header(raw_cookie: str) -> tuple[str, dict[str, Any]]:
    """Normalize HR_COOKIE and return safe, value-free diagnostics.

    Supports:
    - A full Cookie header string (e.g. '_hrank_session=...; other=...')
    - A full header line with a leading 'Cookie:' prefix
    - A raw '_hrank_session' value copied directly from DevTools -> Application -> Cookies
    """
    cleaned = raw_cookie.strip().replace("\r", "").replace("\n", "")
    if cleaned.lower().startswith("cookie:"):
        cleaned = cleaned[len("cookie:"):].strip()
    if len(cleaned) >= 2 and cleaned[0] == cleaned[-1] and cleaned[0] in {'"', "'"}:
        cleaned = cleaned[1:-1].strip()

    auto_wrapped = False
    if cleaned and ";" not in cleaned:
        if "=" not in cleaned:
            cleaned = f"_hrank_session={cleaned}"
            auto_wrapped = True
        else:
            candidate_name = cleaned.split("=", 1)[0].strip()
            if not _COOKIE_NAME_RE.match(candidate_name):
                cleaned = f"_hrank_session={cleaned}"
                auto_wrapped = True

    cookie_names: list[str] = []
    for segment in cleaned.split(";"):
        part = segment.strip()
        if not part or "=" not in part:
            continue
        name = part.split("=", 1)[0].strip()
        if name:
            cookie_names.append(name)

    diagnostics = {
        "cookie_count": len(cookie_names),
        "has_hrank_session": "_hrank_session" in cookie_names,
        "auto_wrapped_session": auto_wrapped,
    }
    return cleaned, diagnostics


class HackerRankClient:
    """Small cookie-authenticated client for HackerRank's observed REST routes."""

    def __init__(self, cookie: str, opener=urlopen):
        self.cookie, self.cookie_diagnostics = normalize_cookie_header(cookie)
        self.opener = opener

    def get_json(self, path: str, params: dict[str, Any] | None = None) -> Any:
        url = BASE + path
        if params:
            url += "?" + urlencode(params)
        referer = BASE + "/"
        if path.rstrip("/") == "/rest/contests/master/submissions":
            referer = BASE + "/submissions/all"
        else:
            challenge_match = re.search(
                r"/rest/contests/([^/]+)/challenges/([^/]+)/submissions/?$",
                path,
            )
            if challenge_match:
                contest_slug, challenge_slug = challenge_match.groups()
                if contest_slug == "master":
                    referer = f"{BASE}/challenges/{challenge_slug}/submissions"
                else:
                    referer = (
                        f"{BASE}/contests/{contest_slug}/challenges/"
                        f"{challenge_slug}/submissions"
                    )
        request = Request(
            url,
            headers={
                "Accept": "application/json",
                "Accept-Language": "en-GB,en;q=0.9",
                "User-Agent": USER_AGENT,
                "Referer": referer,
                "X-Requested-With": "XMLHttpRequest",
                "Cookie": self.cookie,
            },
        )
        last_error: Exception | None = None
        for attempt in range(1, 5):
            sleep_for_api_slot()
            try:
                with self.opener(request, timeout=30) as response:
                    status = getattr(response, "status", 200)
                    raw = response.read()
                if status != 200:
                    raise HackerRankError(f"HTTP {status} for {path}")
                if not raw:
                    raise HackerRankError(f"Empty response for {path}")
                try:
                    return json.loads(raw.decode("utf-8"))
                except (UnicodeDecodeError, json.JSONDecodeError) as exc:
                    raise HackerRankError(
                        f"Non-JSON response for {path}; session may have expired."
                    ) from exc
            except HTTPError as exc:
                if exc.code in (401, 403):
                    raise HackerRankError(
                        f"Authentication/permission denied (HTTP {exc.code}) for {path}"
                    ) from exc
                if exc.code not in (408, 425, 429, 500, 502, 503, 504):
                    raise HackerRankError(f"HTTP {exc.code} for {path}") from exc
                last_error = exc
                retry_after = exc.headers.get("Retry-After") if exc.headers else None
                try:
                    wait = max(2.0, float(retry_after)) if retry_after else 2.0 ** attempt
                except (TypeError, ValueError):
                    wait = 2.0 ** attempt
                time.sleep(min(wait, 90.0))
            except (URLError, TimeoutError, OSError) as exc:
                last_error = exc
                if attempt < 4:
                    time.sleep(2.0 ** attempt)
        raise HackerRankError(
            f"Request failed after retries for {path}: "
            f"{type(last_error).__name__ if last_error else 'unknown error'}"
        ) from last_error

    @staticmethod
    def _page(payload: Any, label: str) -> tuple[list[dict[str, Any]], int | None]:
        if not isinstance(payload, dict):
            raise HackerRankError(f"{label} returned a non-object response.")
        models = payload.get("models")
        if not isinstance(models, list):
            raise HackerRankError(f"{label} response has no models array.")
        total_value = payload.get("total")
        total: int | None = None
        if total_value is not None:
            try:
                total = int(total_value)
            except (TypeError, ValueError) as exc:
                raise HackerRankError(f"{label} returned an invalid total.") from exc
            if total < 0:
                raise HackerRankError(f"{label} returned a negative total.")
        if any(not isinstance(item, dict) for item in models):
            raise HackerRankError(f"{label} contains a malformed record.")
        return models, total

    def fetch_all_offset_pages(
        self, path: str, label: str, *, page_size: int = PAGE_SIZE
    ) -> list[dict[str, Any]]:
        """Fetch all pages and fail if total/offset pagination is incomplete."""
        collected: list[dict[str, Any]] = []
        seen_page_signatures: set[tuple[str, ...]] = set()
        offset = 0
        expected_total: int | None = None

        for page_number in range(1, MAX_PAGES_PER_ENDPOINT + 1):
            payload = self.get_json(path, {"offset": offset, "limit": page_size})
            batch, page_total = self._page(payload, label)
            if expected_total is None:
                expected_total = page_total
            elif page_total is not None and expected_total != page_total:
                raise HackerRankError(
                    f"{label} total changed during pagination "
                    f"({expected_total} -> {page_total}); rerun to get a stable snapshot."
                )

            if not batch:
                if expected_total is not None and offset < expected_total:
                    raise HackerRankError(
                        f"{label} ended at offset {offset}, before reported total "
                        f"{expected_total}."
                    )
                return collected

            signature = tuple(
                str(item.get("id") or item.get("slug") or item.get("contest_id") or "")
                for item in batch
            )
            if signature in seen_page_signatures:
                raise HackerRankError(
                    f"{label} repeated a page at offset {offset}; refusing a partial archive."
                )
            seen_page_signatures.add(signature)
            collected.extend(batch)
            offset += len(batch)

            if expected_total is not None:
                if offset >= expected_total:
                    if offset != expected_total:
                        raise HackerRankError(
                            f"{label} returned more records than its reported total."
                        )
                    return collected
            elif len(batch) < page_size:
                return collected

        raise HackerRankError(
            f"{label} exceeded {MAX_PAGES_PER_ENDPOINT} pages; "
            "refusing to write a partial archive."
        )

    def profile(self, username: str) -> dict[str, Any]:
        payload = self.get_json(
            f"/rest/contests/master/hackers/{quote(username, safe='')}/profile"
        )
        if not isinstance(payload, dict) or not isinstance(payload.get("model"), dict):
            raise HackerRankError(
                f"HackerRank did not return a profile model for {username!r}."
            )
        model = payload["model"]
        returned_username = first_value(model, "username", "user_name", "handle")
        if returned_username and str(returned_username).casefold() != username.casefold():
            raise HackerRankError(
                f"Profile username mismatch: expected {username!r}, "
                f"received {returned_username!r}."
            )
        if first_value(model, "id", "hacker_id", "user_id") is None:
            raise HackerRankError(
                "HackerRank profile did not expose a stable hacker ID; "
                "cannot safely validate submission ownership."
            )
        return model

    def contest_participations(self, username: str) -> list[dict[str, Any]]:
        return self.fetch_all_offset_pages(
            f"/rest/hackers/{quote(username, safe='')}/contest_participation",
            "contest participation",
        )

    def recent_challenges_probe(self, username: str) -> tuple[int | None, bool]:
        """Probe one page only; the full solved-history feed is not needed for archiving.

        The observed community endpoint can expose a long cursor history. Draining it
        on every import adds many upstream calls, while this importer only uses it as
        a non-empty sanity signal. The offset-paginated submissions feed is authoritative.
        """
        path = f"/rest/hackers/{quote(username, safe='')}/recent_challenges"
        payload = self.get_json(path, {"limit": 100, "response_version": "v2"})
        if not isinstance(payload, dict):
            raise HackerRankError("recent challenges returned a non-object response.")

        models = payload.get("models")
        if not isinstance(models, list) or any(not isinstance(item, dict) for item in models):
            raise HackerRankError("recent challenges response has no valid models array.")

        next_cursor = first_value(payload, "cursor", "next_cursor", "nextCursor")
        has_more = bool(next_cursor) or payload.get("last_page") is False
        if not models and has_more:
            # An empty first page with a cursor is not evidence that the account solved
            # nothing; leave the signal unknown and rely on the submissions feed.
            return None, True

        slugs = {
            str(slug)
            for item in models
            if (slug := first_value(item, "ch_slug", "challenge_slug", "slug"))
        }
        # Some response versions omit slugs. A non-empty models page is still a
        # positive signal, but a complete exact count is deliberately not claimed.
        observed = len(slugs) if slugs else len(models)
        return observed, has_more

    def submissions_for_contest(self, contest_slug: str) -> list[dict[str, Any]]:
        """Fetch the bulk submission history recorded by HackerRank's submissions page.

        The master route was captured in a real HAR as
        /rest/contests/master/submissions?offset=0&limit=10 (no trailing slash).
        Other contest slugs use the same route shape but remain best-effort until
        verified against that contest.
        """
        return self.fetch_all_offset_pages(
            f"/rest/contests/{quote(contest_slug, safe='')}/submissions",
            f"bulk submissions for contest {contest_slug}",
            page_size=SUBMISSION_PAGE_SIZE,
        )

    def submission_detail(
        self, contest_slug: str, challenge_slug: str, submission_id: str
    ) -> dict[str, Any]:
        payload = self.get_json(
            f"/rest/contests/{quote(contest_slug, safe='')}/challenges/"
            f"{quote(challenge_slug, safe='')}/submissions/{quote(submission_id, safe='')}"
        )
        if not isinstance(payload, dict) or not isinstance(payload.get("model"), dict):
            raise HackerRankError(
                f"Submission detail {submission_id} has no model object."
            )
        return payload["model"]


def first_value(record: Any, *keys: str) -> Any:
    if not isinstance(record, dict):
        return None
    for key in keys:
        value = record.get(key)
        if value not in (None, ""):
            return value
    return None


def is_accepted_submission(record: dict[str, Any]) -> bool:
    """Use the verdict string; status_code alone is not a reliable verdict."""
    status = first_value(record, "status", "verdict", "result")
    if str(status or "").casefold() != "accepted":
        return False
    solved = record.get("solved")
    if solved is not None:
        return str(solved).strip().casefold() in {"1", "true", "yes"}
    return True


def is_safe_submission_scope(record: dict[str, Any], requested_contest: str) -> bool:
    """Exclude mismatched contests and company/custom assessment submissions."""
    actual_contest = first_value(record, "contest_slug")
    if actual_contest and str(actual_contest).casefold() != requested_contest.casefold():
        return False

    company = record.get("company")
    if company not in (None, "", False, {}):
        return False

    for key in ("custom", "is_custom"):
        value = record.get(key)
        if isinstance(value, str):
            value = value.strip().casefold() in {"1", "true", "yes"}
        if bool(value):
            return False
    return True


def ensure_submission_discovery_is_consistent(
    solved_challenges: int | None,
    records_returned: int,
    owned_records: int,
    accepted_records: int,
) -> None:
    """Fail closed when the submission feed cannot be validated as an archive source."""
    if records_returned > 0 and owned_records == 0:
        raise HackerRankError(
            "The bulk submissions feed returned records, but none matched the "
            "authenticated HackerRank account. Refusing to archive another user's submissions."
        )
    if solved_challenges is None and accepted_records == 0:
        raise HackerRankError(
            "The optional Practice-history probe was unavailable or incomplete, and "
            "the bulk feed contained no Accepted submissions. Refusing to initialize "
            "an unverified empty archive; rerun after the endpoints are available."
        )
    if solved_challenges is not None and solved_challenges > 0 and records_returned == 0:
        raise HackerRankError(
            f"HackerRank reports at least {solved_challenges} solved challenges on the "
            "first Practice-history page, but the bulk submissions feed returned zero "
            "records. HackerRank may return HTTP 200 with an empty list when "
            "'_hrank_session' is expired, invalidated, or belongs to another account. "
            "Refresh HR_COOKIE from a signed-in browser session and re-run."
        )
    if solved_challenges is not None and solved_challenges > 0 and accepted_records == 0:
        raise HackerRankError(
            "Solved challenge history exists, but the account submission feed "
            "contains no Accepted records. Refusing to mark the initial import complete."
        )


def source_code_from_detail(detail: dict[str, Any]) -> str | None:
    """Extract source from the supported submission-detail field aliases."""
    source = first_value(
        detail, "code", "source_code", "source", "solution",
        "answer", "raw_code", "code_bytes"
    )
    if isinstance(source, bytes):
        try:
            source = source.decode("utf-8")
        except UnicodeDecodeError:
            return None
    if isinstance(source, str) and source.strip():
        return source
    return None


def slugify(value: Any, limit: int = 80) -> str:
    text = str(value or "").strip().lower()
    text = re.sub(r"[^a-z0-9]+", "-", text)
    text = re.sub(r"-+", "-", text).strip("-")
    return text[:limit].strip("-") or "unknown"


def extension_for(language: str) -> str:
    value = language.casefold().strip()
    if "c++" in value or value.startswith("cpp"):
        return ".cpp"
    if "c#" in value or "csharp" in value:
        return ".cs"
    if "python" in value or value in {"py", "pypy", "pypy3"}:
        return ".py"
    if "javascript" in value or value in {"js", "node"}:
        return ".js"
    if "typescript" in value or value == "ts":
        return ".ts"
    if "java" in value:
        return ".java"
    if "kotlin" in value:
        return ".kt"
    if "scala" in value:
        return ".scala"
    if "rust" in value:
        return ".rs"
    if value in {"go", "golang"}:
        return ".go"
    if "ruby" in value:
        return ".rb"
    if "php" in value:
        return ".php"
    if "swift" in value:
        return ".swift"
    if "haskell" in value:
        return ".hs"
    if value in {"bash", "sh", "shell"}:
        return ".sh"
    if "sql" in value or value in {"oracle", "db2"}:
        return ".sql"
    if value in {"c", "gnu c", "c11", "c17"} or value.startswith("gnu c"):
        return ".c"
    if value == "r":
        return ".r"
    return ".txt"


def submission_timestamp(submission: dict[str, Any]) -> str:
    """Return the first valid original timestamp; tolerate placeholder zero fields."""
    fields = (
        "created_at_epoch",
        "created_at",
        "createdAt",
        "timestamp",
        "submitted_at",
    )
    invalid: list[str] = []
    for field in fields:
        raw = submission.get(field)
        if raw in (None, ""):
            continue
        try:
            if isinstance(raw, (int, float)) or str(raw).strip().isdigit():
                stamp = int(float(raw))
                if stamp <= 0:
                    raise ValueError("timestamp must be positive")
                parsed = datetime.fromtimestamp(stamp, tz=timezone.utc)
            else:
                text = str(raw).strip().replace("Z", "+00:00")
                parsed = datetime.fromisoformat(text)
                if parsed.tzinfo is None:
                    parsed = parsed.replace(tzinfo=timezone.utc)
                parsed = parsed.astimezone(timezone.utc)
            return parsed.replace(microsecond=0).isoformat().replace("+00:00", "Z")
        except (TypeError, ValueError, OverflowError, OSError):
            invalid.append(f"{field}={raw!r}")
    if invalid:
        raise ValueError(
            f"Submission {submission.get('id')} has no valid original timestamp "
            f"({', '.join(invalid)})."
        )
    raise ValueError(
        f"Submission {submission.get('id')} has no original submission timestamp."
    )


def submission_identity(
    submission: dict[str, Any], expected_hacker_id: str, username: str
) -> bool:
    hacker_id = first_value(submission, "hacker_id", "hackerId", "user_id")
    if hacker_id is not None:
        return str(hacker_id) == expected_hacker_id
    hacker_username = first_value(submission, "hacker_username", "username", "handle")
    if hacker_username is not None:
        return str(hacker_username).casefold() == username.casefold()
    raise HackerRankError(
        f"Submission {submission.get('id')} has no owner identity field; "
        "refusing to archive unverified code."
    )


def submission_path(
    submission: dict[str, Any], contest_slug: str
) -> str:
    challenge = submission.get("challenge")
    if not isinstance(challenge, dict):
        raise ValueError(f"Submission {submission.get('id')} has no challenge metadata.")
    challenge_slug = first_value(challenge, "slug", "challenge_slug")
    if not challenge_slug:
        raise ValueError(f"Submission {submission.get('id')} has no challenge slug.")
    raw_id = first_value(submission, "id", "submission_id", "submissionId")
    if raw_id is None or not str(raw_id).isdigit():
        raise ValueError(f"Submission has invalid ID: {raw_id!r}.")
    language = str(first_value(submission, "language", "lang") or "")
    if not language:
        raise ValueError(f"Submission {raw_id} has no language metadata.")
    return (
        f"{PLATFORM_DIR}/{slugify(contest_slug)}/"
        f"{slugify(challenge_slug)}/{raw_id}{extension_for(language)}"
    )


def submission_commit_message(
    submission: dict[str, Any], contest_slug: str
) -> str:
    challenge = submission.get("challenge") or {}
    challenge_name = first_value(challenge, "name", "title") or challenge.get("slug") or "Unknown"
    submission_id = first_value(submission, "id", "submission_id", "submissionId")
    return (
        f"[HackerRank] {contest_slug} - {challenge_name} "
        f"(submission {submission_id})"
    ).replace("\r", " ").replace("\n", " ")


def load_state(repo: Any, branch: str) -> dict[str, Any]:
    try:
        stored = repo.get_contents(STATE_PATH, ref=branch)
    except GithubException as exc:
        if exc.status == 404:
            return {"schema_version": 1, "platform": "hackerrank", "username": HR_USERNAME}
        raise
    state = json.loads(stored.decoded_content.decode("utf-8"))
    if not isinstance(state, dict):
        raise ValueError(f"{STATE_PATH} must contain a JSON object.")
    stored_username = state.get("username")
    if stored_username and str(stored_username).casefold() != HR_USERNAME.casefold():
        raise RuntimeError(
            f"{STATE_PATH} belongs to {stored_username!r}, not {HR_USERNAME!r}; "
            "refusing to mix accounts."
        )
    state.update({
        "schema_version": 1,
        "platform": "hackerrank",
        "username": HR_USERNAME,
    })
    return state


def existing_submission_ids(repo: Any, branch: str) -> tuple[set[str], set[str]]:
    ref = repo.get_git_ref(f"heads/{branch}")
    tree = repo.get_git_tree(ref.object.sha, recursive=True)
    if tree.truncated:
        raise RuntimeError(
            "GitHub returned a truncated repository tree. Refusing to sync because "
            "existing HackerRank submissions cannot be detected safely."
        )
    ids: set[str] = set()
    paths: set[str] = set()
    pattern = re.compile(r"/(\d+)\.[A-Za-z0-9]+$")
    for entry in tree.tree:
        if entry.type != "blob" or not entry.path.startswith(f"{PLATFORM_DIR}/"):
            continue
        match = pattern.search(entry.path)
        if match:
            ids.add(match.group(1))
            paths.add(entry.path)
    return ids, paths


def wait_for_github_mutation_slot() -> None:
    global _last_github_mutation_at
    delay = GITHUB_MUTATION_INTERVAL_SECONDS - (
        time.monotonic() - _last_github_mutation_at
    )
    if delay > 0:
        time.sleep(delay)
    _last_github_mutation_at = time.monotonic()


def github_retry_delay(error: GithubException, attempt: int = 1) -> float | None:
    """Return a bounded retry delay for rate limits and transient GitHub failures."""
    status = error.status
    if status not in (403, 429) and status not in GITHUB_TRANSIENT_STATUSES:
        return None

    headers = getattr(error, "headers", {}) or {}
    retry_after = headers.get("Retry-After")
    if retry_after:
        try:
            return max(1.0, float(retry_after))
        except (TypeError, ValueError):
            pass

    if status in (403, 429):
        reset = headers.get("X-RateLimit-Reset")
        if reset:
            try:
                return max(1.0, float(reset) - time.time() + 1.0)
            except (TypeError, ValueError):
                pass
        if "rate limit" in str(error).casefold():
            return 60.0
        return None

    # GitHub occasionally returns transient 5xx/timeout responses for ref updates.
    # Exponential backoff gives the API time to recover without stalling forever.
    return min(60.0, 5.0 * (2 ** max(0, attempt - 1)))


def branch_head_matches(repo: Any, branch: str, expected_sha: str) -> bool:
    """Check whether a ref update succeeded even though GitHub returned a 5xx."""
    try:
        current_ref = repo.get_git_ref(f"heads/{branch}")
    except GithubException as exc:
        print(
            "Could not verify the branch after a transient GitHub response "
            f"(HTTP {exc.status}); the same commit will be retried."
        )
        return False
    return current_ref.object.sha == expected_sha


def get_branch_parent(repo: Any, branch: str) -> tuple[Any, Any]:
    for attempt in range(1, 6):
        try:
            ref = repo.get_git_ref(f"heads/{branch}")
            parent = repo.get_git_commit(ref.object.sha)
            return ref, parent
        except GithubException as exc:
            delay = github_retry_delay(exc, attempt)
            if delay is None or attempt == 5:
                raise
            message = "rate limit" if exc.status in (403, 429) else f"HTTP {exc.status}"
            print(f"GitHub {message}; waiting {delay:.0f}s ({attempt}/5)...")
            time.sleep(delay)
    raise RuntimeError("Unable to read GitHub branch parent after retries.")


def commit_sync_state(repo: Any, branch: str, state: dict[str, Any]) -> Any:
    """Persist initialization metadata even when a successful scan found no files."""
    ref, parent = get_branch_parent(repo, branch)
    payload = json.dumps(state, ensure_ascii=False, indent=2) + "\n"
    for attempt in range(1, 6):
        commit = None
        try:
            entry = InputGitTreeElement(
                path=STATE_PATH,
                mode="100644",
                type="blob",
                content=payload,
            )
            wait_for_github_mutation_slot()
            tree = repo.create_git_tree([entry], parent.tree)
            wait_for_github_mutation_slot()
            commit = repo.create_git_commit(
                "[HackerRank] Initialize sync state",
                tree,
                [parent],
            )
            wait_for_github_mutation_slot()
            ref.edit(commit.sha)
            return commit
        except GithubException as exc:
            delay = github_retry_delay(exc, attempt)
            if delay is not None:
                message = "rate limit" if exc.status in (403, 429) else f"HTTP {exc.status}"
                if attempt < 5:
                    print(
                        f"GitHub {message}; waiting {delay:.0f}s before retry "
                        f"({attempt}/5)..."
                    )
                    time.sleep(delay)
                if (
                    exc.status in GITHUB_TRANSIENT_STATUSES
                    and commit is not None
                    and branch_head_matches(repo, branch, commit.sha)
                ):
                    print("GitHub confirmed the initialization commit despite the transient response.")
                    return commit
                if attempt < 5:
                    continue
            if exc.status in (409, 422) and attempt < 5:
                print("Default branch moved; refreshing its parent and retrying...")
                time.sleep(attempt * 2)
                ref, parent = get_branch_parent(repo, branch)
                continue
            raise
    raise RuntimeError("Unable to persist HackerRank sync initialization state.")


def commit_submission(
    repo: Any,
    ref: Any,
    parent: Any,
    path: str,
    source: str,
    submission: dict[str, Any],
    contest_slug: str,
    state: dict[str, Any],
) -> Any:
    date = submission_timestamp(submission)
    author = InputGitAuthor(GITHUB_AUTHOR_NAME, GITHUB_AUTHOR_EMAIL, date)
    committer = InputGitAuthor(
        GITHUB_COMMITTER_NAME, GITHUB_COMMITTER_EMAIL, date
    )
    entries = {
        path: source,
        STATE_PATH: json.dumps(state, ensure_ascii=False, indent=2) + "\n",
    }
    for attempt in range(1, 6):
        commit = None
        try:
            tree_entries = [
                InputGitTreeElement(
                    path=entry_path,
                    mode="100644",
                    type="blob",
                    content=body,
                )
                for entry_path, body in sorted(entries.items())
            ]
            wait_for_github_mutation_slot()
            tree = repo.create_git_tree(tree_entries, parent.tree)
            wait_for_github_mutation_slot()
            commit = repo.create_git_commit(
                submission_commit_message(submission, contest_slug),
                tree,
                [parent],
                author,
                committer,
            )
            wait_for_github_mutation_slot()
            ref.edit(commit.sha)
            return commit
        except GithubException as exc:
            delay = github_retry_delay(exc, attempt)
            if delay is not None:
                message = "rate limit" if exc.status in (403, 429) else f"HTTP {exc.status}"
                if attempt < 5:
                    print(
                        f"GitHub {message}; waiting {delay:.0f}s before retry "
                        f"({attempt}/5)..."
                    )
                    time.sleep(delay)

                # A PATCH /git/refs request can succeed on GitHub even when its
                # response is a transient 5xx. Confirm the target before replaying
                # the commit so we do not create a duplicate commit on the next run.
                if (
                    exc.status in GITHUB_TRANSIENT_STATUSES
                    and commit is not None
                    and branch_head_matches(repo, repo.default_branch, commit.sha)
                ):
                    print(
                        "GitHub confirmed submission "
                        f"{first_value(submission, 'id', 'submission_id')} "
                        "was committed despite the transient response."
                    )
                    return commit

                if attempt < 5:
                    continue
            if exc.status in (409, 422) and attempt < 5:
                print("Default branch moved; refreshing its parent and retrying...")
                time.sleep(attempt * 2)
                ref, parent = get_branch_parent(repo, repo.default_branch)
                continue
            raise
    raise RuntimeError("Unable to commit HackerRank submission after retries.")


def main() -> None:
    validate_config()
    print("=== HackerRank Cloud Sync ===")
    print(f"Account: {HR_USERNAME}")
    print(f"Repository: {GITHUB_REPOSITORY}")
    print(f"Mode: {'DRY RUN (no GitHub writes)' if DRY_RUN else 'IMPORT'}")

    github = Github(auth=Auth.Token(GITHUB_TOKEN), timeout=45)
    repo = github.get_repo(GITHUB_REPOSITORY)
    branch = repo.default_branch
    state = load_state(repo, branch)
    exported_ids, existing_paths = existing_submission_ids(repo, branch)
    previous_export_count = int(state.get("exported_submission_count") or 0)
    has_verified_exports = bool(exported_ids) or previous_export_count > 0
    initial_backfill = not bool(state.get("initialized")) or not has_verified_exports
    sync_mode = "initial-backfill" if initial_backfill else "incremental"

    if os.getenv("GITHUB_EVENT_NAME") == "schedule" and initial_backfill:
        print(
            "Scheduled run skipped: no successful initial archive exists yet. "
            "Run HackerRank Daily Sync manually, review the dry run, then import."
        )
        return

    print(f"Sync mode: {sync_mode}")
    print(f"Already archived submission IDs: {len(exported_ids)}")

    client = HackerRankClient(HR_COOKIE)
    diag = client.cookie_diagnostics
    print(
        f"Cookie diagnostics: {diag['cookie_count']} cookie(s) parsed; "
        f"_hrank_session={'present' if diag['has_hrank_session'] else 'MISSING'}"
        + (" (auto-wrapped raw value)" if diag["auto_wrapped_session"] else "")
    )
    if not diag["has_hrank_session"]:
        raise HackerRankError(
            "HR_COOKIE does not contain '_hrank_session' "
            f"(parsed {diag['cookie_count']} other cookie(s)). "
            "On HackerRank, '_hrank_session' is HttpOnly and is omitted by document.cookie. "
            "Set HR_COOKIE to the '_hrank_session' value from DevTools -> Application -> "
            "Cookies -> https://www.hackerrank.com (or the full Cookie header from "
            "DevTools -> Network -> Request Headers)."
        )
    profile = client.profile(HR_USERNAME)
    hacker_id = str(first_value(profile, "id", "hacker_id", "user_id"))
    participations = client.contest_participations(HR_USERNAME)

    contest_names: dict[str, str] = {"master": "Practice"}
    for item in participations:
        slug = first_value(item, "slug", "contest_slug")
        if slug:
            contest_names[str(slug)] = str(first_value(item, "name", "contest_name") or slug)

    print(f"Contest scopes discovered: {len(contest_names)}")
    try:
        solved_challenges, practice_history_has_more = client.recent_challenges_probe(
            HR_USERNAME
        )
    except HackerRankError as exc:
        # This endpoint is a sanity signal only. The per-account, offset-paginated
        # submissions feed remains the source of truth for the archive.
        solved_challenges = None
        practice_history_has_more = False
        print(
            "WARNING: Practice-history probe unavailable; continuing with the "
            f"ownership-verified submissions feed: {exc}"
        )
    if solved_challenges is None:
        print(
            "Practice challenge probe: unavailable or inconclusive; "
            "the submissions feed will be validated independently."
        )
    else:
        suffix = (
            " (more history exists; intentionally not paginated)"
            if practice_history_has_more
            else ""
        )
        print(
            f"Practice challenges observed on first page: {solved_challenges}{suffix}"
        )

    all_records: dict[str, tuple[str, dict[str, Any]]] = {}
    raw_records_returned = 0
    owned_records = 0
    safe_records = 0
    unavailable_contests: list[str] = []

    for contest_slug in contest_names:
        try:
            records = client.submissions_for_contest(contest_slug)
        except HackerRankError as exc:
            if contest_slug == "master":
                raise
            unavailable_contests.append(contest_slug)
            print(
                f"WARNING: bulk submissions unavailable for contest "
                f"{contest_slug}; skipping this unverified scope: {exc}"
            )
            continue

        raw_records_returned += len(records)
        contest_owned = 0
        contest_safe = 0
        for record in records:
            if not submission_identity(record, hacker_id, HR_USERNAME):
                continue
            owned_records += 1
            contest_owned += 1
            if not is_safe_submission_scope(record, contest_slug):
                continue
            safe_records += 1
            contest_safe += 1

            submission_id = first_value(record, "id", "submission_id", "submissionId")
            if submission_id is None:
                raise HackerRankError(
                    f"{contest_slug} returned an owned submission without an ID."
                )

            normalized = dict(record)
            normalized["id"] = str(submission_id)
            challenge = normalized.get("challenge")
            if not isinstance(challenge, dict):
                challenge = {}
            challenge_slug = (
                first_value(challenge, "slug", "challenge_slug")
                or first_value(normalized, "challenge_slug", "slug")
            )
            challenge_name = first_value(challenge, "name", "title") or first_value(
                normalized, "name", "title"
            )
            if challenge_slug:
                challenge.setdefault("slug", str(challenge_slug))
            if challenge_name:
                challenge.setdefault("name", str(challenge_name))
            normalized["challenge"] = challenge
            all_records[str(submission_id)] = (contest_slug, normalized)

        print(
            f"  {contest_slug}: raw records {len(records)}; "
            f"account-owned {contest_owned}; in-scope {contest_safe}"
        )

    accepted = [
        (submission_id, contest_slug, record)
        for submission_id, (contest_slug, record) in all_records.items()
        if is_accepted_submission(record)
    ]
    ensure_submission_discovery_is_consistent(
        solved_challenges, raw_records_returned, safe_records, len(accepted)
    )
    print(f"Account submissions discovered: {len(all_records)}")
    print(f"Accepted submissions discovered: {len(accepted)}")
    if unavailable_contests:
        print("Unverified contest scopes skipped: " + ", ".join(unavailable_contests))

    pending: list[tuple[str, str, str, dict[str, Any], str]] = []
    missing_source: list[str] = []
    missing_metadata: list[str] = []
    skipped_existing = 0

    for submission_id, contest_slug, preview in accepted:
        if submission_id in exported_ids:
            skipped_existing += 1
            continue
        try:
            challenge = preview.get("challenge") or {}
            challenge_slug = (
                first_value(challenge, "slug", "challenge_slug")
                or first_value(preview, "challenge_slug", "slug")
            )
            if not challenge_slug:
                raise ValueError("submission list record has no challenge slug")

            detail = client.submission_detail(
                contest_slug, str(challenge_slug), submission_id
            )
            detail_owner_id = first_value(
                detail, "hacker_id", "hackerId", "user_id"
            )
            detail_owner_name = first_value(
                detail, "hacker_username", "username", "handle"
            )
            if detail_owner_id is not None or detail_owner_name is not None:
                if not submission_identity(detail, hacker_id, HR_USERNAME):
                    raise HackerRankError(
                        f"Submission detail owner mismatch for {submission_id}."
                    )
            detail_id = first_value(detail, "id", "submission_id")
            if detail_id is not None and str(detail_id) != submission_id:
                raise HackerRankError(
                    f"Submission detail ID mismatch for {submission_id}."
                )
            if not is_safe_submission_scope(detail, contest_slug):
                print(
                    f"WARNING: skipping out-of-scope assessment submission {submission_id}."
                )
                continue
            detail_status = first_value(detail, "status", "verdict", "result")
            if detail_status is not None and not is_accepted_submission(detail):
                raise HackerRankError(
                    f"Submission {submission_id} detail did not confirm Accepted status."
                )

            merged = dict(preview)
            for key, value in detail.items():
                if value not in (None, ""):
                    merged[key] = value
            merged["id"] = submission_id
            detail_challenge_slug = first_value(
                merged, "challenge_slug", "slug"
            ) or challenge_slug
            challenge_data = dict(challenge) if isinstance(challenge, dict) else {}
            challenge_data.setdefault("slug", detail_challenge_slug)
            challenge_data.setdefault(
                "name", first_value(merged, "name", "title") or challenge_slug
            )
            merged["challenge"] = challenge_data

            source = source_code_from_detail(detail)
            if source is None:
                missing_source.append(submission_id)
                print(f"WARNING: no source for submission {submission_id}; will retry.")
                continue
            if not first_value(merged, "language", "lang"):
                raise ValueError("submission language is absent from list and detail")
            path = submission_path(merged, contest_slug)
            submission_timestamp(merged)
            if path in existing_paths:
                skipped_existing += 1
                continue
            pending.append((submission_id, contest_slug, path, merged, source))
        except (KeyError, TypeError, ValueError, HackerRankError) as exc:
            # An API/detail failure is retryable: it is deliberately not recorded as exported.
            missing_metadata.append(submission_id)
            print(f"WARNING: cannot prepare submission {submission_id}: {exc}")

    pending.sort(
        key=lambda item: (
            submission_timestamp(item[3]),
            int(item[0]) if item[0].isdigit() else item[0],
        )
    )
    print(f"New Accepted submissions with source: {len(pending)}")
    print(f"Already present: {skipped_existing}")
    print(f"Missing source (will retry): {len(missing_source)}")
    print(f"Missing metadata/detail (will retry): {len(missing_metadata)}")

    if DRY_RUN:
        for _submission_id, _contest, candidate_path, _record, _source in pending[:10]:
            print(f"  Missing: {candidate_path}")
        if len(pending) > 10:
            print(f"  ... and {len(pending) - 10} more missing files")
        print("Dry run completed; no files or commits were created.")
        return
    if not pending:
        print("No missing HackerRank submissions to export.")
        if initial_backfill and not state.get("initialized"):
            started = datetime.now(timezone.utc).isoformat()
            state.update({
                "schema_version": 1,
                "platform": "hackerrank",
                "username": HR_USERNAME,
                "initialized": True,
                "initial_backfill_started_at": started,
                "sync_mode": sync_mode,
                "last_sync_utc": started,
                "last_scan_submission_count": len(all_records),
                "last_scan_accepted_count": len(accepted),
                "exported_submission_count": len(exported_ids),
                "last_run_missing_source_count": len(missing_source),
                "last_run_missing_source_ids_sample": missing_source[:100],
                "last_run_missing_metadata_count": len(missing_metadata),
                "last_run_missing_metadata_ids_sample": missing_metadata[:100],
                "commit_strategy": "one-accepted-submission-per-commit",
                "commit_timestamp_source": "HackerRank created_at / created_at_epoch",
            })
            commit_sync_state(repo, branch, state)
            print("Initialization marker committed; scheduled incremental sync is enabled.")
        return

    ref, parent = get_branch_parent(repo, branch)
    started = datetime.now(timezone.utc).isoformat()
    initial_exported_count = len(exported_ids)
    for index, (submission_id, contest_slug, path, submission, source) in enumerate(
        pending, start=1
    ):
        next_state = dict(state)
        next_state.update({
            "schema_version": 1,
            "platform": "hackerrank",
            "username": HR_USERNAME,
            "initialized": True,
            "initial_backfill_started_at": state.get("initial_backfill_started_at") or started,
            "sync_mode": sync_mode,
            "last_sync_utc": started,
            "last_scan_submission_count": len(all_records),
            "last_scan_accepted_count": len(accepted),
            "exported_submission_count": initial_exported_count + index,
            "last_run_missing_source_count": len(missing_source),
            "last_run_missing_source_ids_sample": missing_source[:100],
            "last_run_missing_metadata_count": len(missing_metadata),
            "last_run_missing_metadata_ids_sample": missing_metadata[:100],
            "commit_strategy": "one-accepted-submission-per-commit",
            "commit_timestamp_source": "HackerRank created_at / created_at_epoch",
        })
        parent = commit_submission(
            repo, ref, parent, path, source, submission, contest_slug, next_state
        )
        state = next_state
        exported_ids.add(submission_id)
        print(f"Committed {submission_id} ({index}/{len(pending)}): {path}")

    print("HackerRank sync completed.")
    print(f"Exported this run: {len(pending)}")
    print(f"Total exported IDs: {len(exported_ids)}")
    if missing_source or missing_metadata:
        print(
            "::warning::Some submissions were not exported and were not marked "
            "complete. They will be retried on the next run."
        )


if __name__ == "__main__":
    try:
        main()
    except Exception as exc:
        print(f"::error::{exc}")
        raise
