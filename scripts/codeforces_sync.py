#!/usr/bin/env python3
"""Cloud sync of Codeforces Accepted submissions into this repository.

Each Accepted submission is exported in its own Git commit. Both the author
and committer timestamps are set to Codeforces' original creationTimeSeconds.

The repository tree is the idempotency ledger: a submission file and the
compact sync status file are written atomically in the same commit. This lets
an interrupted backfill resume without a growing per-submission JSON index.
"""

from __future__ import annotations

import base64
import hashlib
import json
import os
import random
import re
import string
import time
from datetime import datetime, timezone
from typing import Any

import requests
from github import Auth, Github, GithubException, InputGitTreeElement
from github.InputGitAuthor import InputGitAuthor

CF_API_BASE = "https://codeforces.com/api"
CF_API_KEY = os.environ.get("CF_API_KEY", "").strip()
CF_API_SECRET = os.environ.get("CF_API_SECRET", "").strip()
CF_HANDLE = os.environ.get("CF_HANDLE", "").strip()
GITHUB_TOKEN = os.environ.get("GITHUB_TOKEN", "").strip()
GITHUB_REPOSITORY = os.environ.get("GITHUB_REPOSITORY", "").strip()

PLATFORM_DIR = "platforms/codeforces/contests"
STATE_PATH = "metadata/codeforces-sync.json"

PAGE_SIZE = 1000
API_MIN_INTERVAL_SECONDS = 2.05
# A submission uses three content-generating Git Data API writes (tree, commit,
# ref update). 7.3 seconds between writes stays below GitHub's 500/hour general
# content-generation limit while also exceeding its 1-second minimum pause.
GITHUB_MUTATION_INTERVAL_SECONDS = 7.3
GITHUB_AUTHOR_NAME = "RealThanhNguyxnn"
GITHUB_AUTHOR_EMAIL = "274720769+RealThanhNguyxn@users.noreply.github.com"
GITHUB_COMMITTER_NAME = "github-actions[bot]"
GITHUB_COMMITTER_EMAIL = "41898282+github-actions[bot]@users.noreply.github.com"

_last_api_request_started = 0.0
_last_github_mutation_at = 0.0
_http = requests.Session()


def validate_config() -> None:
    required = {
        "CF_API_KEY": CF_API_KEY,
        "CF_API_SECRET": CF_API_SECRET,
        "CF_HANDLE": CF_HANDLE,
        "GITHUB_TOKEN": GITHUB_TOKEN,
        "GITHUB_REPOSITORY": GITHUB_REPOSITORY,
    }
    missing = [name for name, value in required.items() if not value]
    if missing:
        raise RuntimeError(
            "Missing configuration: "
            + ", ".join(missing)
            + ". See docs/SYNC_SETUP.md."
        )


def codeforces_api(method: str, params: dict[str, str] | None = None) -> Any:
    """Call a signed Codeforces API method and respect its 2-second rate limit."""
    global _last_api_request_started

    delay = API_MIN_INTERVAL_SECONDS - (
        time.monotonic() - _last_api_request_started
    )
    if delay > 0:
        time.sleep(delay)

    signed_params = dict(params or {})
    signed_params["apiKey"] = CF_API_KEY
    signed_params["time"] = str(int(time.time()))

    # Codeforces signature format: rand + SHA512(rand/method?sorted_params#secret).
    rand = "".join(
        random.SystemRandom().choices(string.ascii_lowercase + string.digits, k=6)
    )
    canonical_params = "&".join(
        f"{key}={value}" for key, value in sorted(signed_params.items())
    )
    signature_base = f"{rand}/{method}?{canonical_params}#{CF_API_SECRET}"
    signed_params["apiSig"] = (
        rand + hashlib.sha512(signature_base.encode("utf-8")).hexdigest()
    )

    _last_api_request_started = time.monotonic()
    response = _http.get(
        f"{CF_API_BASE}/{method}",
        params=signed_params,
        headers={"User-Agent": "Competitive-Programming-Archive/1.0"},
        timeout=60,
    )
    response.raise_for_status()

    payload = response.json()
    if payload.get("status") != "OK":
        raise RuntimeError(
            f"Codeforces API {method} failed: "
            f"{payload.get('comment', 'unknown API error')}"
        )
    return payload["result"]


def verify_codeforces_account() -> None:
    users = codeforces_api("user.info", {"handles": CF_HANDLE})
    if not users:
        raise RuntimeError(f"Codeforces handle not found: {CF_HANDLE}")

    actual_handle = str(users[0].get("handle", ""))
    if actual_handle.casefold() != CF_HANDLE.casefold():
        raise RuntimeError(
            f"Codeforces returned handle {actual_handle!r}, "
            f"but CF_HANDLE is {CF_HANDLE!r}."
        )
    print(f"Authenticated Codeforces account: {actual_handle}")


def fetch_all_submissions() -> list[dict[str, Any]]:
    """Fetch the full available history, newest first, with requested sources."""
    all_submissions: list[dict[str, Any]] = []
    start = 1
    page = 1

    while True:
        print(f"Fetching Codeforces history page {page} (from={start})...")
        batch = codeforces_api(
            "user.status",
            {
                "handle": CF_HANDLE,
                "from": str(start),
                "count": str(PAGE_SIZE),
                "includeSources": "true",
            },
        )
        if not batch:
            break

        all_submissions.extend(batch)
        if len(batch) < PAGE_SIZE:
            break

        start += PAGE_SIZE
        page += 1

    print(f"Fetched {len(all_submissions)} submissions.")
    return all_submissions


def fetch_contests() -> dict[int, dict[str, Any]]:
    contests = codeforces_api("contest.list", {"gym": "false"})
    return {int(contest["id"]): contest for contest in contests}


def slugify(value: str, limit: int = 80) -> str:
    """Return a filesystem-safe, URL-like slug."""
    value = str(value).strip().lower()
    value = re.sub(r"[^a-z0-9]+", "-", value)
    value = re.sub(r"-+", "-", value).strip("-")
    return (value[:limit].strip("-") or "unknown")


def extension_for(language: str) -> str:
    """Map Codeforces language labels to file extensions."""
    value = language.lower()

    # Order matters: C++ must be checked before plain C.
    if "c++" in value or "clang++" in value:
        return ".cpp"
    if "c#" in value or "csharp" in value:
        return ".cs"
    if "python" in value or "pypy" in value:
        return ".py"
    if "java" in value:
        return ".java"
    if "kotlin" in value:
        return ".kt"
    if "javascript" in value or "node.js" in value:
        return ".js"
    if "typescript" in value:
        return ".ts"
    if "rust" in value:
        return ".rs"
    if value == "go" or value.startswith("go "):
        return ".go"
    if "haskell" in value:
        return ".hs"
    if "ruby" in value:
        return ".rb"
    if "php" in value:
        return ".php"
    if "scala" in value:
        return ".scala"
    if "ocaml" in value:
        return ".ml"
    if "pascal" in value or "delphi" in value or "fpc" in value:
        return ".pas"
    if "perl" in value:
        return ".pl"
    if value in {"c", "gnu c", "gnu c11", "gnu c17"} or value.startswith("gnu c"):
        return ".c"
    return ".txt"


def source_from_submission(submission: dict[str, Any]) -> str | None:
    """Read sourceCode or sourceBase64, depending on API payload version."""
    raw_source = submission.get("sourceCode")
    if isinstance(raw_source, str) and raw_source:
        return raw_source

    encoded_source = submission.get("sourceBase64")
    if isinstance(encoded_source, str) and encoded_source:
        try:
            return base64.b64decode(encoded_source, validate=True).decode(
                "utf-8", errors="replace"
            )
        except (ValueError, TypeError):
            return None
    return None


def submission_commit_date(submission: dict[str, Any]) -> str:
    """Return the original Codeforces submission time as an ISO-8601 UTC date."""
    raw_timestamp = submission.get("creationTimeSeconds")
    try:
        timestamp = int(raw_timestamp)
        if timestamp <= 0:
            raise ValueError
        return (
            datetime.fromtimestamp(timestamp, tz=timezone.utc)
            .replace(microsecond=0)
            .isoformat()
            .replace("+00:00", "Z")
        )
    except (TypeError, ValueError, OverflowError, OSError) as error:
        raise ValueError(
            f"Submission {submission.get('id')} has an invalid "
            f"creationTimeSeconds value: {raw_timestamp!r}"
        ) from error


def submission_path(
    submission: dict[str, Any],
    contests: dict[int, dict[str, Any]],
) -> str:
    problem = submission.get("problem") or {}
    contest_id_value = submission.get("contestId") or problem.get("contestId")
    if contest_id_value is None:
        raise ValueError(
            f"Submission {submission.get('id')} has no contest ID; cannot build a stable path."
        )

    contest_id = int(contest_id_value)
    contest = contests.get(contest_id, {})
    contest_name = str(contest.get("name") or f"Contest {contest_id}")
    contest_folder = f"{contest_id}-{slugify(contest_name, 70)}"

    problem_index = re.sub(
        r"[^A-Za-z0-9]+", "", str(problem.get("index") or "X")
    ) or "X"
    problem_name = slugify(str(problem.get("name") or "problem"), 70)
    problem_folder = f"{problem_index}-{problem_name}"

    language = str(submission.get("programmingLanguage") or "")
    extension = extension_for(language)
    submission_id = int(submission["id"])

    return (
        f"{PLATFORM_DIR}/{contest_folder}/{problem_folder}/"
        f"{submission_id}{extension}"
    )


def load_state(repo: Any, branch: str) -> dict[str, Any]:
    """Load compact run metadata; old per-ID ledgers are migrated away."""
    try:
        stored = repo.get_contents(STATE_PATH, ref=branch)
    except GithubException as error:
        if error.status == 404:
            return {
                "schema_version": 2,
                "platform": "codeforces",
                "handle": CF_HANDLE,
            }
        raise

    state = json.loads(stored.decoded_content.decode("utf-8"))
    if not isinstance(state, dict):
        raise ValueError(f"{STATE_PATH} must contain a JSON object.")
    if state.get("handle") and state["handle"].casefold() != CF_HANDLE.casefold():
        raise RuntimeError(
            f"{STATE_PATH} belongs to {state['handle']!r}, not {CF_HANDLE!r}. "
            "Refusing to mix accounts in one export ledger."
        )

    # The actual source files are now the durable, atomic idempotency ledger.
    # Keep historical summary fields but stop carrying an ever-growing ID map.
    state.pop("submissions", None)
    state["schema_version"] = 2
    state["platform"] = "codeforces"
    state["handle"] = CF_HANDLE
    return state


def existing_submission_paths(repo: Any, branch: str) -> set[str]:
    """Read the branch tree once; existing submission files prevent duplicates."""
    ref = repo.get_git_ref(f"heads/{branch}")
    tree = repo.get_git_tree(ref.object.sha, recursive=True)
    if tree.truncated:
        raise RuntimeError(
            "GitHub returned a truncated repository tree. Refusing to sync because "
            "existing submissions cannot be detected safely."
        )

    pattern = re.compile(r"/\d+\.[A-Za-z0-9]+$")
    return {
        entry.path
        for entry in tree.tree
        if entry.type == "blob"
        and entry.path.startswith(f"{PLATFORM_DIR}/")
        and pattern.search(entry.path)
    }


def submission_commit_message(
    submission: dict[str, Any],
    contests: dict[int, dict[str, Any]],
) -> str:
    problem = submission.get("problem") or {}
    contest_id = int(submission.get("contestId") or problem.get("contestId") or 0)
    contest_name = str(
        contests.get(contest_id, {}).get("name") or f"Contest {contest_id}"
    )
    index = str(problem.get("index") or "X")
    problem_name = str(problem.get("name") or "Unknown problem")
    submission_id = int(submission["id"])
    return (
        f"[Codeforces] {contest_name} - {index}. {problem_name} "
        f"(submission {submission_id})"
    ).replace("\r", " ").replace("\n", " ")


def wait_for_github_mutation_slot() -> None:
    """Pause between every GitHub content-generating mutation."""
    global _last_github_mutation_at
    delay = GITHUB_MUTATION_INTERVAL_SECONDS - (
        time.monotonic() - _last_github_mutation_at
    )
    if delay > 0:
        time.sleep(delay)
    _last_github_mutation_at = time.monotonic()


def github_retry_delay(error: GithubException) -> float | None:
    """Return a safe delay for explicit GitHub rate-limit responses."""
    if error.status not in (403, 429):
        return None

    headers = getattr(error, "headers", {}) or {}
    retry_after = headers.get("Retry-After")
    if retry_after:
        try:
            return max(1.0, float(retry_after))
        except (TypeError, ValueError):
            pass

    reset = headers.get("X-RateLimit-Reset")
    if reset:
        try:
            return max(1.0, float(reset) - time.time() + 1.0)
        except (TypeError, ValueError):
            pass

    if "rate limit" in str(error).casefold():
        return 60.0
    return None


def get_branch_parent(repo: Any, branch: str) -> tuple[Any, Any]:
    """Fetch the branch ref and parent commit, retrying transient rate limits."""
    for attempt in range(1, 6):
        try:
            ref = repo.get_git_ref(f"heads/{branch}")
            parent = repo.get_git_commit(ref.object.sha)
            return ref, parent
        except GithubException as error:
            retry_delay = github_retry_delay(error)
            if retry_delay is None or attempt == 5:
                raise
            print(
                f"GitHub rate limit while reading the branch parent; "
                f"waiting {retry_delay:.0f}s ({attempt}/5)..."
            )
            time.sleep(retry_delay)

    raise RuntimeError("Unable to read the current branch parent after retries.")


def commit_submission(
    repo: Any,
    branch: str,
    ref: Any,
    parent: Any,
    path: str,
    source: str,
    submission: dict[str, Any],
    state: dict[str, Any],
    contests: dict[int, dict[str, Any]],
) -> Any:
    """Create exactly one timestamped commit for one Accepted submission."""
    date = submission_commit_date(submission)
    author = InputGitAuthor(
        GITHUB_AUTHOR_NAME,
        GITHUB_AUTHOR_EMAIL,
        date,
    )
    committer = InputGitAuthor(
        GITHUB_COMMITTER_NAME,
        GITHUB_COMMITTER_EMAIL,
        date,
    )
    entries = {
        path: source,
        STATE_PATH: json.dumps(state, ensure_ascii=False, indent=2) + "\n",
    }

    for attempt in range(1, 6):
        try:
            tree_entries = [
                InputGitTreeElement(
                    path=entry_path,
                    mode="100644",
                    type="blob",
                    content=content,
                )
                for entry_path, content in sorted(entries.items())
            ]
            wait_for_github_mutation_slot()
            tree = repo.create_git_tree(tree_entries, parent.tree)
            wait_for_github_mutation_slot()
            commit = repo.create_git_commit(
                submission_commit_message(submission, contests),
                tree,
                [parent],
                author,
                committer,
            )
            wait_for_github_mutation_slot()
            ref.edit(commit.sha)
            return commit
        except GithubException as error:
            rate_limit_delay = github_retry_delay(error)
            if rate_limit_delay is not None and attempt < 5:
                print(
                    f"GitHub rate limit reached; waiting {rate_limit_delay:.0f}s "
                    f"before retry ({attempt}/5)..."
                )
                time.sleep(rate_limit_delay)
                continue

            if error.status in (409, 422) and attempt < 5:
                print(
                    f"Default branch moved; retrying submission "
                    f"{submission['id']} ({attempt}/5)..."
                )
                time.sleep(attempt * 2)
                ref, parent = get_branch_parent(repo, branch)
                continue
            raise


def main() -> None:
    validate_config()

    print("=== Codeforces Cloud Sync ===")
    print(f"Account: {CF_HANDLE}")
    print(f"Repository: {GITHUB_REPOSITORY}")

    github = Github(auth=Auth.Token(GITHUB_TOKEN), timeout=45)
    repo = github.get_repo(GITHUB_REPOSITORY)
    branch = repo.default_branch
    state = load_state(repo, branch)

    verify_codeforces_account()
    all_submissions = fetch_all_submissions()
    accepted = [
        submission
        for submission in all_submissions
        if submission.get("verdict") == "OK"
    ]
    contests = fetch_contests()
    active_phases = {"CODING", "PENDING_SYSTEM_TEST", "SYSTEM_TEST"}
    active_contest_ids = {
        contest_id
        for contest_id, contest in contests.items()
        if contest.get("phase") in active_phases
    }

    existing_paths = existing_submission_paths(repo, branch)
    print(f"Accepted submissions in history: {len(accepted)}")
    print(f"Already exported submission files: {len(existing_paths)}")

    exportable: list[tuple[str, str, dict[str, Any]]] = []
    missing_source: list[int] = []
    missing_metadata: list[int] = []
    deferred_active_contest: list[int] = []

    for submission in accepted:
        submission_id = int(submission["id"])

        try:
            path = submission_path(submission, contests)
            # Check the repository tree before fetching/decoding source. This also
            # repairs safely after an interrupted run without consulting old state.
            if path in existing_paths:
                continue
            submission_commit_date(submission)
        except (KeyError, TypeError, ValueError) as error:
            missing_metadata.append(submission_id)
            print(
                f"WARNING: cannot prepare submission {submission_id}: {error}"
            )
            continue

        problem = submission.get("problem") or {}
        contest_id = submission.get("contestId") or problem.get("contestId")
        if contest_id is not None and int(contest_id) in active_contest_ids:
            deferred_active_contest.append(submission_id)
            print(
                f"Deferred submission {submission_id}: "
                "its contest is still active."
            )
            continue

        source = source_from_submission(submission)
        if source is None:
            missing_source.append(submission_id)
            print(
                f"WARNING: source unavailable for submission {submission_id}; "
                "it will be retried on a later run."
            )
            continue

        exportable.append((path, source, submission))

    # Parent commits form a chronological chain among the imported submissions.
    exportable.sort(
        key=lambda item: (
            int(item[2]["creationTimeSeconds"]),
            int(item[2]["id"]),
        )
    )

    print(f"New Accepted submissions to commit: {len(exportable)}")
    if not exportable:
        print("No new source files to export.")
        print(f"Missing source: {len(missing_source)}")
        print(f"Missing required metadata: {len(missing_metadata)}")
        print(f"Deferred during active contests: {len(deferred_active_contest)}")
        return

    # Resolve the current ref and parent commit once. Reuse the returned commit
    # as the next parent so each submission needs only tree + commit + ref writes.
    ref, parent = get_branch_parent(repo, branch)
    initial_exported_count = len(existing_paths)
    run_started_utc = datetime.now(timezone.utc).isoformat()
    for index, (path, source, submission) in enumerate(exportable, start=1):
        next_state = dict(state)
        next_state.update(
            {
                "schema_version": 2,
                "platform": "codeforces",
                "handle": CF_HANDLE,
                "last_sync_utc": run_started_utc,
                "last_scan_total": len(all_submissions),
                "last_scan_accepted": len(accepted),
                "exported_submission_count": initial_exported_count + index,
                "last_run_missing_source_ids": missing_source,
                "last_run_missing_metadata_ids": missing_metadata,
                "last_run_deferred_active_contest_ids": deferred_active_contest,
                "commit_strategy": "one-accepted-submission-per-commit",
                "commit_timestamp_source": "creationTimeSeconds",
            }
        )

        parent = commit_submission(
            repo,
            branch,
            ref,
            parent,
            path,
            source,
            submission,
            next_state,
            contests,
        )
        state = next_state
        existing_paths.add(path)

        print(
            f"Committed submission {submission['id']} "
            f"({index}/{len(exportable)}): {path}"
        )

    print("Codeforces sync completed.")
    print(f"Exported this run: {len(exportable)}")
    print(f"Total exported submission files: {len(existing_paths)}")
    print(f"Missing source (will retry): {len(missing_source)}")
    print(f"Missing metadata (will retry): {len(missing_metadata)}")
    print(f"Deferred during active contests: {len(deferred_active_contest)}")

    if missing_source or missing_metadata:
        print(
            "::warning::Some submissions were not exported and were not marked "
            "complete. They will be retried on a later run."
        )


if __name__ == "__main__":
    try:
        main()
    except Exception as error:
        print(f"::error::{error}")
        raise
