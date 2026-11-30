#!/usr/bin/env python3
"""Cloud sync of Codeforces Accepted submissions into this repository.

The first run backfills accessible history. Subsequent runs scan the history
again and export only unseen Accepted submission IDs. Every Accepted version
is stored independently so language variants and later improvements are kept.

Source code is requested with the signed Codeforces API's includeSources=true.
"""

from __future__ import annotations

import base64
import hashlib
import json
import os
import random
import re
import string
import sys
import time
from datetime import datetime, timezone
from typing import Any

import requests
from github import Auth, Github, GithubException, InputGitTreeElement

CF_API_BASE = "https://codeforces.com/api"
CF_API_KEY = os.environ.get("CF_API_KEY", "").strip()
CF_API_SECRET = os.environ.get("CF_API_SECRET", "").strip()
CF_HANDLE = os.environ.get("CF_HANDLE", "").strip()
GITHUB_TOKEN = os.environ.get("GITHUB_TOKEN", "").strip()
GITHUB_REPOSITORY = os.environ.get("GITHUB_REPOSITORY", "").strip()

PLATFORM_DIR = "platforms/codeforces/contests"
STATE_PATH = "metadata/codeforces-sync.json"

PAGE_SIZE = 1000
FILES_PER_COMMIT = 40
API_MIN_INTERVAL_SECONDS = 2.05
_last_api_request_started = 0.0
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
    try:
        stored = repo.get_contents(STATE_PATH, ref=branch)
    except GithubException as error:
        if error.status == 404:
            return {
                "schema_version": 1,
                "platform": "codeforces",
                "handle": CF_HANDLE,
                "submissions": {},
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
    state.setdefault("submissions", {})
    return state


def commit_batch(
    repo: Any,
    branch: str,
    files: dict[str, str],
    state: dict[str, Any],
) -> None:
    """Commit files and their ledger atomically; retry if another sync moved main."""
    entries = dict(files)
    entries[STATE_PATH] = json.dumps(
        state, ensure_ascii=False, indent=2
    ) + "\n"

    for attempt in range(1, 4):
        ref = repo.get_git_ref(f"heads/{branch}")
        parent = repo.get_git_commit(ref.object.sha)
        tree_entries = [
            InputGitTreeElement(
                path=path,
                mode="100644",
                type="blob",
                content=content,
            )
            for path, content in sorted(entries.items())
        ]
        tree = repo.create_git_tree(tree_entries, parent.tree)
        commit = repo.create_git_commit(
            f"[Codeforces Sync] Export {len(files)} Accepted submission(s)",
            tree,
            [parent],
        )

        try:
            ref.edit(commit.sha)
            return
        except GithubException as error:
            if error.status not in (409, 422) or attempt == 3:
                raise
            print(f"Default branch moved; retrying commit ({attempt}/3)...")
            time.sleep(attempt * 2)


def main() -> None:
    validate_config()

    print("=== Codeforces Cloud Sync ===")
    print(f"Account: {CF_HANDLE}")
    print(f"Repository: {GITHUB_REPOSITORY}")

    github = Github(auth=Auth.Token(GITHUB_TOKEN), timeout=45)
    repo = github.get_repo(GITHUB_REPOSITORY)
    branch = repo.default_branch
    state = load_state(repo, branch)
    exported = dict(state.get("submissions", {}))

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

    pending = [
        submission
        for submission in accepted
        if str(submission.get("id")) not in exported
    ]

    print(f"Accepted submissions in history: {len(accepted)}")
    print(f"Already exported submission IDs: {len(exported)}")
    print(f"New Accepted submissions to inspect: {len(pending)}")

    exportable: list[tuple[str, str, dict[str, Any]]] = []
    missing_source: list[int] = []
    missing_metadata: list[int] = []
    deferred_active_contest: list[int] = []

    for submission in pending:
        submission_id = int(submission["id"])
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

        try:
            path = submission_path(submission, contests)
        except (KeyError, TypeError, ValueError) as error:
            missing_metadata.append(submission_id)
            print(
                f"WARNING: cannot build path for submission {submission_id}: {error}"
            )
            continue

        exportable.append((path, source, submission))

    if not exportable:
        print("No new source files to export.")
        print(f"Missing source: {len(missing_source)}")
        print(f"Missing required metadata: {len(missing_metadata)}")
        print(f"Deferred during active contests: {len(deferred_active_contest)}")
        return

    for start in range(0, len(exportable), FILES_PER_COMMIT):
        batch = exportable[start : start + FILES_PER_COMMIT]
        file_map = {path: source for path, source, _ in batch}
        next_state = dict(state)
        next_exported = dict(exported)

        for path, _source, submission in batch:
            next_exported[str(submission["id"])] = path

        next_state.update(
            {
                "schema_version": 1,
                "platform": "codeforces",
                "handle": CF_HANDLE,
                "last_sync_utc": datetime.now(timezone.utc).isoformat(),
                "last_scan_total": len(all_submissions),
                "last_scan_accepted": len(accepted),
                "exported_submission_count": len(next_exported),
                "last_run_missing_source_ids": missing_source,
                "last_run_missing_metadata_ids": missing_metadata,
                "last_run_deferred_active_contest_ids": deferred_active_contest,
                "submissions": next_exported,
            }
        )

        # Persist each batch's solution files and IDs in the same commit.
        commit_batch(repo, branch, file_map, next_state)
        state = next_state
        exported = next_exported

        done = min(start + len(batch), len(exportable))
        print(f"Committed {len(batch)} files ({done}/{len(exportable)} this run).")

    print("Codeforces sync completed.")
    print(f"Exported this run: {len(exportable)}")
    print(f"Total exported submission IDs: {len(exported)}")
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
