#!/usr/bin/env python3
"""Read-only HackerRank API feasibility probe. Never writes solution files."""
from __future__ import annotations

import argparse
import json
import os
import sys
import time
from urllib.error import HTTPError, URLError
from urllib.parse import urlencode
from urllib.request import Request, urlopen

BASE = "https://www.hackerrank.com"
USER_AGENT = "competitive-programming-archive/1.0 (+GitHub Actions read-only probe)"
MAX_RECENT_CHALLENGE_PAGES = 25


class ProbeError(RuntimeError):
    pass


class HackerRankClient:
    def __init__(self, cookie: str, opener=urlopen, pause: float = 0.15):
        self.cookie, self.opener, self.pause = cookie.strip(), opener, pause

    def get_json(self, path: str, params: dict | None = None):
        url = BASE + path
        if params:
            url += "?" + urlencode(params)
        headers = {"Accept": "application/json", "User-Agent": USER_AGENT}
        if self.cookie:
            headers["Cookie"] = self.cookie
        request = Request(url, headers=headers)
        try:
            with self.opener(request, timeout=25) as response:
                status = getattr(response, "status", 200)
                if status != 200:
                    raise ProbeError(f"HTTP {status} for {path}")
                payload = json.loads(response.read().decode("utf-8"))
        except HTTPError as exc:
            if exc.code in (401, 403):
                raise ProbeError(
                    f"Authentication/permission denied (HTTP {exc.code}) for {path}"
                ) from exc
            raise ProbeError(f"HTTP {exc.code} for {path}") from exc
        except (URLError, TimeoutError, json.JSONDecodeError) as exc:
            raise ProbeError(f"Request failed for {path}: {type(exc).__name__}") from exc
        time.sleep(self.pause)
        return payload

    def recent_challenges(
        self, username: str, page_limit: int = MAX_RECENT_CHALLENGE_PAGES
    ):
        """Read the v2 recent-challenges cursor endpoint, failing on truncated scans."""
        if not 1 <= page_limit <= MAX_RECENT_CHALLENGE_PAGES:
            raise ValueError(
                f"page_limit must be between 1 and {MAX_RECENT_CHALLENGE_PAGES}"
            )

        path = f"/rest/hackers/{username}/recent_challenges"
        cursor, results, seen = None, [], set()
        for page_number in range(1, page_limit + 1):
            params = {"limit": 100, "response_version": "v2"}
            if cursor:
                params["cursor"] = cursor
            payload = self.get_json(path, params)
            batch = extract_items(payload)
            results.extend(batch)
            next_cursor = find_cursor(payload)
            if not next_cursor:
                return results
            if next_cursor in seen:
                raise ProbeError(
                    "Recent-challenges pagination returned a repeated cursor; "
                    "history completeness cannot be confirmed."
                )
            if not batch:
                raise ProbeError(
                    "Recent-challenges pagination returned a cursor with an empty page."
                )
            if page_number == page_limit:
                raise ProbeError(
                    f"Recent-challenges scan exceeded the {page_limit}-page limit; "
                    "history completeness cannot be confirmed."
                )
            seen.add(next_cursor)
            cursor = next_cursor
        return results

    def submissions(self, slug: str):
        payload = self.get_json(
            f"/rest/contests/master/challenges/{slug}/submissions/",
            {"offset": 0, "limit": 10},
        )
        return extract_items(payload)

    def submission_detail(self, slug: str, submission_id: str):
        candidates = [
            f"/rest/contests/master/challenges/{slug}/submissions/{submission_id}",
            f"/rest/contests/master/submissions/{submission_id}",
        ]
        errors = []
        for path in candidates:
            try:
                payload = self.get_json(path)
                model = payload.get("model", payload) if isinstance(payload, dict) else payload
                if isinstance(model, dict):
                    return model
            except ProbeError as exc:
                errors.append(str(exc))
        raise ProbeError(
            "No submission detail endpoint returned a record: " + "; ".join(errors)
        )


def extract_items(payload):
    if isinstance(payload, list):
        return payload
    if not isinstance(payload, dict):
        return []
    for key in ("models", "submissions", "models_data", "data", "results"):
        value = payload.get(key)
        if isinstance(value, list):
            return value
        if isinstance(value, dict):
            nested = extract_items(value)
            if nested:
                return nested
    return []


def find_cursor(payload):
    if not isinstance(payload, dict):
        return None
    for key in ("next_cursor", "nextCursor", "cursor"):
        value = payload.get(key)
        if isinstance(value, str) and value:
            return value
    for value in payload.values():
        if isinstance(value, dict):
            found = find_cursor(value)
            if found:
                return found
    return None


def first_value(record, *keys):
    for key in keys:
        value = record.get(key) if isinstance(record, dict) else None
        if value not in (None, ""):
            return value
    return None


def summarize(username, challenges, client, max_challenges):
    report = {
        "username": username,
        "challenge_records": len(challenges),
        "challenge_samples": [],
        "submission_list_ok": 0,
        "submission_detail_ok": 0,
        "accepted_records": 0,
        "source_code_found": 0,
        "limitations": [],
    }
    unique = {}
    for item in challenges:
        if not isinstance(item, dict):
            continue
        slug = first_value(item, "slug", "challenge_slug", "slug_name", "id")
        if slug:
            unique[str(slug)] = item

    for slug, item in list(unique.items())[:max_challenges]:
        sample = {
            "slug": slug,
            "title": first_value(item, "name", "title", "challenge_name"),
        }
        try:
            submissions = client.submissions(slug)
            report["submission_list_ok"] += 1
            sample["submission_count_returned"] = len(submissions)
            accepted = [
                submission
                for submission in submissions
                if str(
                    first_value(submission, "status", "verdict", "result") or ""
                ).lower()
                == "accepted"
            ]
            report["accepted_records"] += len(accepted)
            candidates = accepted or submissions[:1]
            if candidates:
                submission_id = first_value(
                    candidates[0], "id", "submission_id", "submissionId"
                )
                if submission_id is not None:
                    detail = client.submission_detail(slug, str(submission_id))
                    report["submission_detail_ok"] += 1
                    code = first_value(
                        detail, "code", "source", "solution", "answer", "raw_code",
                        "code_bytes"
                    )
                    sample["detail_fields"] = sorted(detail.keys())
                    sample["source_code_found"] = (
                        isinstance(code, str) and bool(code.strip())
                    )
                    sample["language"] = (
                        first_value(detail, "language", "lang")
                        or first_value(candidates[0], "language", "lang")
                    )
                    sample["timestamp_available"] = bool(
                        first_value(
                            detail, "created_at", "createdAt", "timestamp", "time",
                            "submitted_at"
                        )
                        or first_value(
                            candidates[0], "created_at", "createdAt", "timestamp", "time"
                        )
                    )
                    if sample["source_code_found"]:
                        report["source_code_found"] += 1
                else:
                    sample["detail_error"] = "No submission ID field in list record"
        except ProbeError as exc:
            sample["error"] = str(exc)
        report["challenge_samples"].append(sample)

    if not challenges:
        report["limitations"].append(
            "Recent-challenges endpoint returned no records; history discovery is unproven."
        )
    if report["submission_list_ok"] == 0:
        report["limitations"].append("No challenge submission list could be read.")
    if report["submission_detail_ok"] == 0:
        report["limitations"].append("No submission detail record could be read.")
    if report["source_code_found"] == 0:
        report["limitations"].append(
            "No real source code was found; a full sync must not be enabled."
        )
    return report


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--username", default=os.getenv("HR_USERNAME"))
    parser.add_argument("--max-challenges", type=int, default=None)
    parser.add_argument(
        "--page-limit",
        type=int,
        default=MAX_RECENT_CHALLENGE_PAGES,
    )
    args = parser.parse_args(argv)

    raw_max_challenges = (
        args.max_challenges
        if args.max_challenges is not None
        else os.getenv("HR_MAX_CHALLENGES", "10")
    )
    try:
        max_challenges = int(raw_max_challenges)
    except (TypeError, ValueError):
        parser.error("HR_MAX_CHALLENGES/--max-challenges must be a positive integer.")
    if max_challenges <= 0:
        parser.error("HR_MAX_CHALLENGES/--max-challenges must be a positive integer.")
    if not 1 <= args.page_limit <= MAX_RECENT_CHALLENGE_PAGES:
        parser.error(
            f"--page-limit must be between 1 and {MAX_RECENT_CHALLENGE_PAGES}."
        )

    cookie = os.getenv("HR_COOKIE", "")
    if not args.username:
        parser.error("Set HR_USERNAME (repository Actions variable).")
    if not cookie:
        parser.error(
            "Set HR_COOKIE (repository Actions secret); never pass it on the command line."
        )

    client = HackerRankClient(cookie)
    try:
        challenges = client.recent_challenges(args.username, args.page_limit)
        report = summarize(args.username, challenges, client, max_challenges)
    except ProbeError as exc:
        report = {
            "username": args.username,
            "fatal_error": str(exc),
            "limitations": ["Probe could not establish complete API access."],
        }
    print(json.dumps(report, indent=2, ensure_ascii=False))
    return 0 if report.get("source_code_found", 0) else 2


if __name__ == "__main__":
    sys.exit(main())
