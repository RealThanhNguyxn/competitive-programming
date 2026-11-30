#!/usr/bin/env python3
"""Import the latest accepted Codeforces solution for each solved problem.

Uses the signed Codeforces API (including source code for the authenticated
account) and GitHub's Git Data API. Intended for GitHub Actions; no browser
extension, personal access token, or always-on computer is required.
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
TARGET_DIR = os.environ.get("GITHUB_TARGET_DIR", "codeforces").strip(" /")
STATE_PATH = f"{TARGET_DIR}/pushed.json" if TARGET_DIR else "pushed.json"

PAGE_SIZE = 1000
FILES_PER_COMMIT = 40
CF_MIN_INTERVAL_SECONDS = 2.05
_last_cf_request = 0.0

LANGUAGE_EXTENSIONS = (
    (("c++",), ".cpp"),
    (("c#",), ".cs"),
    (("python", "pypy"), ".py"),
    (("java",), ".java"),
    (("kotlin",), ".kt"),
    (("javascript", "node.js"), ".js"),
    (("typescript",), ".ts"),
    (("rust",), ".rs"),
    (("go",), ".go"),
    (("haskell",), ".hs"),
    (("ruby",), ".rb"),
    (("php",), ".php"),
    (("scala",), ".scala"),
    (("ocaml",), ".ml"),
    (("pascal", "delphi", "fpc"), ".pas"),
    (("perl",), ".pl"),
)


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
            + ". Add CF_API_KEY and CF_API_SECRET as Actions secrets, "
            + "and CF_HANDLE as a repository Actions variable."
        )


def cf_api_request(method: str, params: dict[str, str] | None = None) -> Any:
    """Call a signed Codeforces API method while respecting its 2-second limit."""
    global _last_cf_request

    wait_for = CF_MIN_INTERVAL_SECONDS - (time.monotonic() - _last_cf_request)
    if wait_for > 0:
        time.sleep(wait_for)

    signed = dict(params or {})
    signed["apiKey"] = CF_API_KEY
    signed["time"] = str(int(time.time()))

    # Codeforces signature: rand + SHA512(rand/method?sorted_params#secret).
    rand = "".join(random.choices(string.ascii_lowercase + string.digits, k=6))
    query = "&".join(f"{key}={value}" for key, value in sorted(signed.items()))
    signature_input = f"{rand}/{method}?{query}#{CF_API_SECRET}"
    signed["apiSig"] = rand + hashlib.sha512(signature_input.encode("utf-8")).hexdigest()
    _last_cf_request = time.monotonic()

    response = requests.get(f"{CF_API_BASE}/{method}", params=signed, timeout=60)
    response.raise_for_status()
    payload = response.json()
    if payload.get("status") != "OK":
        comment = payload.get("comment", "Unknown Codeforces API error")
        raise RuntimeError(f"Codeforces API {method} failed: {comment}")
    return payload["result"]


def fetch_accepted_submissions() -> list[dict[str, Any]]:
    """Fetch full submission history with sources, then retain Accepted entries."""
    submissions: list[dict[str, Any]] = []
    offset = 1
    page = 1

    while True:
        print(f"Fetching Codeforces submission page {page} (from={offset})...")
        batch = cf_api_request(
            "user.status",
            {
                "handle": CF_HANDLE,
                "from": str(offset),
                "count": str(PAGE_SIZE),
                "includeSources": "true",
            },
        )
        if not batch:
            break

        submissions.extend(batch)
        if len(batch) < PAGE_SIZE:
            break

        offset += PAGE_SIZE
        page += 1

    accepted = [item for item in submissions if item.get("verdict") == "OK"]
    print(
        f"Found {len(accepted)} Accepted submissions "
        f"across {len(submissions)} total submissions."
    )
    return accepted


def fetch_contest_names() -> dict[int, str]:
    contests = cf_api_request("contest.list", {"gym": "false"})
    return {
        int(item["id"]): str(item.get("name") or f"Contest_{item['id']}")
        for item in contests
    }


def latest_per_problem(
    submissions: list[dict[str, Any]],
) -> list[dict[str, Any]]:
    """Keep the newest Accepted submission for each (contestId, problem index)."""
    latest: dict[tuple[int, str], dict[str, Any]] = {}

    for submission in submissions:
        problem = submission.get("problem") or {}
        contest_id = submission.get("contestId") or problem.get("contestId")
        index = str(problem.get("index") or "")
        if contest_id is None or not index:
            continue

        key = (int(contest_id), index)
        current = latest.get(key)
        if current is None or int(submission.get("id", 0)) > int(current.get("id", 0)):
            latest[key] = submission

    return sorted(latest.values(), key=lambda item: int(item.get("id", 0)))


def safe_name(value: str, max_length: int = 120) -> str:
    value = re.sub(r'[<>:"/\\|?*\x00-\x1f]', "_", str(value))
    value = re.sub(r"\s+", "_", value).strip("_. ")
    return (value or "Unknown")[:max_length]


def extension_for(language: str) -> str:
    normalized = language.lower()
    for tokens, extension in LANGUAGE_EXTENSIONS:
        if any(token in normalized for token in tokens):
            return extension

    if normalized in {"c", "gnu c", "gnu c11", "gnu c17"} or normalized.startswith("gnu c1"):
        return ".c"
    return ".txt"


def source_from_submission(submission: dict[str, Any]) -> str | None:
    encoded = submission.get("sourceBase64")
    if encoded:
        try:
            return base64.b64decode(encoded, validate=True).decode(
                "utf-8", errors="replace"
            )
        except (ValueError, TypeError):
            return None

    raw_source = submission.get("sourceCode")
    if isinstance(raw_source, str) and raw_source:
        return raw_source
    return None


def solution_path(
    submission: dict[str, Any], contest_names: dict[int, str]
) -> str:
    problem = submission.get("problem") or {}
    contest_id = int(submission.get("contestId") or problem.get("contestId"))
    contest_name = contest_names.get(contest_id, f"Contest_{contest_id}")
    contest_folder = safe_name(f"{contest_name}_{contest_id}")
    index = safe_name(str(problem.get("index") or "X"), 30)
    title = safe_name(str(problem.get("name") or "Unknown"))
    language = str(submission.get("programmingLanguage") or "")
    filename = f"{index}_{title}{extension_for(language)}"
    relative = f"{contest_folder}/{filename}"
    return f"{TARGET_DIR}/{relative}" if TARGET_DIR else relative


def load_state(repo: Any, branch: str) -> dict[str, Any]:
    try:
        stored = repo.get_contents(STATE_PATH, ref=branch)
        state = json.loads(stored.decoded_content.decode("utf-8"))
        if not isinstance(state, dict):
            raise ValueError("pushed.json must contain a JSON object")
        state.setdefault("pushed_ids", [])
        state.setdefault("problems", {})
        return state
    except GithubException as error:
        if error.status == 404:
            return {"schema_version": 1, "pushed_ids": [], "problems": {}}
        raise


def commit_batch(
    repo: Any,
    branch: str,
    files: dict[str, str],
    state: dict[str, Any],
) -> None:
    """Commit files and matching state atomically, retrying if the branch moved."""
    entries = dict(files)
    entries[STATE_PATH] = json.dumps(state, ensure_ascii=False, indent=2) + "\n"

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
            f"[Codeforces Sync] Add or update {len(files)} solution files",
            tree,
            [parent],
        )

        try:
            ref.edit(commit.sha, force=False)
            return
        except GithubException as error:
            if error.status not in (409, 422) or attempt == 3:
                raise
            print(f"Branch moved during sync; retrying commit ({attempt}/3)...")
            time.sleep(attempt * 2)


def main() -> None:
    validate_config()

    print(f"Codeforces account: {CF_HANDLE}")
    print(f"Target repository: {GITHUB_REPOSITORY}")
    print(f"Target directory: {TARGET_DIR or '(repository root)'}")

    github = Github(auth=Auth.Token(GITHUB_TOKEN), timeout=30)
    repo = github.get_repo(GITHUB_REPOSITORY)
    branch = repo.default_branch
    state = load_state(repo, branch)
    pushed_ids = {int(item) for item in state.get("pushed_ids", [])}

    accepted = fetch_accepted_submissions()
    if not accepted:
        print("No Accepted submissions found; nothing to sync.")
        return

    selected = latest_per_problem(accepted)
    pending = [
        item for item in selected if int(item.get("id", 0)) not in pushed_ids
    ]

    print(f"Unique solved problems: {len(selected)}")
    print(f"New latest solutions to export: {len(pending)}")
    if not pending:
        print("Already up to date.")
        return

    contest_names = fetch_contest_names()
    exportable: list[tuple[dict[str, Any], str, str]] = []
    missing_source = 0

    for submission in pending:
        source = source_from_submission(submission)
        if source is None:
            problem = submission.get("problem") or {}
            print(
                "WARNING: source unavailable for "
                f"{problem.get('index', '?')} - {problem.get('name', '?')} "
                f"(submission {submission.get('id')})."
            )
            missing_source += 1
            continue

        exportable.append(
            (submission, solution_path(submission, contest_names), source)
        )

    if not exportable:
        raise RuntimeError(
            "No source code was returned. Confirm that CF_API_KEY and "
            "CF_API_SECRET belong to CF_HANDLE. Codeforces only returns "
            "includeSources for your own account."
        )

    for start in range(0, len(exportable), FILES_PER_COMMIT):
        batch = exportable[start : start + FILES_PER_COMMIT]
        file_map = {path: source for _, path, source in batch}
        batch_ids = {int(submission["id"]) for submission, _, _ in batch}
        batch_problems = {
            (
                f"{submission.get('contestId') or submission.get('problem', {}).get('contestId')}-"
                f"{submission.get('problem', {}).get('index')}"
            ): int(submission["id"])
            for submission, _, _ in batch
        }

        # Store the IDs in the same commit as their source files, so a partial
        # historical import can safely resume on the next run.
        pushed_ids.update(batch_ids)
        problems = dict(state.get("problems", {}))
        problems.update(batch_problems)
        state = {
            "schema_version": 1,
            "handle": CF_HANDLE,
            "last_sync_utc": datetime.now(timezone.utc).isoformat(),
            "pushed_ids": sorted(pushed_ids),
            "problems": problems,
        }

        commit_batch(repo, branch, file_map, state)
        current = min(start + len(batch), len(exportable))
        print(f"Committed {len(batch)} solution files ({current}/{len(exportable)}).")

    print(
        f"Sync complete. Exported {len(exportable)} latest solutions; "
        f"missing source: {missing_source}."
    )
    print(f"Tracked submission IDs: {len(pushed_ids)}.")

    if missing_source:
        print(
            "::warning::Some latest Accepted submissions did not include "
            "source code; they were not marked as synced and will be retried."
        )


if __name__ == "__main__":
    try:
        main()
    except Exception as error:
        print(f"::error::{error}")
        sys.exit(1)
