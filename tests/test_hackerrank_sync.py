import json
import unittest

from github import GithubException
from unittest.mock import MagicMock, patch
from urllib.parse import parse_qs, urlparse

from scripts.hackerrank_sync import (
    HackerRankClient,
    HackerRankError,
    commit_submission,
    commit_sync_state,
    extension_for,
    existing_submission_ids,
    github_retry_delay,
    ensure_submission_discovery_is_consistent,
    is_accepted_submission,
    is_safe_submission_scope,
    normalize_cookie_header,
    slugify,
    source_code_from_detail,
    submission_identity,
    submission_path,
    submission_timestamp,
)


class FakeResponse:
    status = 200

    def __init__(self, payload):
        self.raw = json.dumps(payload).encode("utf-8")

    def read(self):
        return self.raw

    def __enter__(self):
        return self

    def __exit__(self, *_args):
        return False


class HackerRankSyncTests(unittest.TestCase):
    def test_accepted_verdict_supports_aliases_and_solved_flag_not_status_code(self):
        for field in ("status", "verdict", "result"):
            with self.subTest(field=field):
                self.assertTrue(is_accepted_submission({field: "Accepted"}))
                self.assertFalse(is_accepted_submission({field: "Wrong Answer"}))
        self.assertTrue(is_accepted_submission({"status": "Accepted", "solved": 1}))
        self.assertTrue(is_accepted_submission({"status": "Accepted", "status_code": 2}))
        self.assertFalse(is_accepted_submission({"status": "Accepted", "solved": 0}))
        self.assertFalse(is_accepted_submission({"status": "Wrong Answer", "status_code": 2}))

    def test_submission_scope_excludes_other_contests_and_assessments(self):
        self.assertTrue(is_safe_submission_scope({"status": "Accepted"}, "master"))
        self.assertFalse(
            is_safe_submission_scope({"contest_slug": "private-contest"}, "master")
        )
        self.assertFalse(
            is_safe_submission_scope({"company": {"name": "Example"}}, "master")
        )
        self.assertFalse(is_safe_submission_scope({"is_custom": True}, "master"))
        self.assertFalse(is_safe_submission_scope({"custom": "true"}, "master"))

    def test_empty_bulk_feed_with_solved_challenges_fails_closed(self):
        with self.assertRaisesRegex(HackerRankError, "at least 12 solved challenges"):
            ensure_submission_discovery_is_consistent(12, 0, 0, 0)

    def test_empty_bulk_feed_with_unavailable_practice_probe_fails_closed(self):
        with self.assertRaisesRegex(HackerRankError, "unverified empty archive"):
            ensure_submission_discovery_is_consistent(None, 0, 0, 0)

    def test_unavailable_practice_probe_does_not_block_verified_accepted_feed(self):
        ensure_submission_discovery_is_consistent(None, 469, 469, 292)

    def test_bulk_feed_without_matching_account_records_fails_closed(self):
        with self.assertRaisesRegex(HackerRankError, "none matched"):
            ensure_submission_discovery_is_consistent(12, 5, 0, 0)

    def test_solved_history_without_accepted_records_fails_closed(self):
        with self.assertRaisesRegex(HackerRankError, "contains no Accepted"):
            ensure_submission_discovery_is_consistent(12, 5, 3, 0)

    def test_source_extraction_supports_all_observed_field_aliases(self):
        for field in (
            "code", "source_code", "source", "solution",
            "answer", "raw_code", "code_bytes"
        ):
            with self.subTest(field=field):
                self.assertEqual(
                    source_code_from_detail({field: "print('hello')"}),
                    "print('hello')",
                )
        self.assertEqual(
            source_code_from_detail({"code_bytes": b"print('bytes')"}),
            "print('bytes')",
        )
        self.assertIsNone(source_code_from_detail({"language": "python"}))

    @patch("scripts.hackerrank_sync.wait_for_github_mutation_slot")
    def test_empty_initial_import_can_persist_initialization_marker(self, _wait):
        repo = MagicMock()
        parent = repo.get_git_commit.return_value
        parent.tree = MagicMock()
        ref = MagicMock()
        repo.get_git_ref.return_value = ref
        repo.create_git_commit.return_value.sha = "initialized-sha"

        state = {
            "schema_version": 1,
            "platform": "hackerrank",
            "username": "thanhnguyxn",
            "initialized": True,
        }
        commit_sync_state(repo, "main", state)

        entries = repo.create_git_tree.call_args.args[0]
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]._identity["path"], "metadata/hackerrank-sync.json")
        self.assertIn('"initialized": true', entries[0]._identity["content"])
        self.assertEqual(
            repo.create_git_commit.call_args.args[0],
            "[HackerRank] Initialize sync state",
        )
        ref.edit.assert_called_once_with("initialized-sha")

    @patch("scripts.hackerrank_sync.sleep_for_api_slot")
    def test_offset_pagination_fetches_all_records(self, _sleep):
        payloads = [
            {"models": [{"id": 1}], "total": 2},
            {"models": [{"id": 2}], "total": 2},
        ]
        urls = []

        def opener(request, timeout=30):
            urls.append(request.full_url)
            return FakeResponse(payloads.pop(0))

        client = HackerRankClient("session=cookie", opener=opener)
        records = client.fetch_all_offset_pages(
            "/rest/contests/master/submissions/", "practice submissions", page_size=1
        )

        self.assertEqual([item["id"] for item in records], [1, 2])
        self.assertEqual(
            [parse_qs(urlparse(url).query)["offset"][0] for url in urls],
            ["0", "1"],
        )

    @patch("scripts.hackerrank_sync.sleep_for_api_slot")
    def test_recent_challenges_probe_reads_only_first_page_even_when_cursor_exists(self, _sleep):
        urls = []

        def opener(request, timeout=30):
            urls.append(request.full_url)
            return FakeResponse({
                "models": [
                    {"ch_slug": "two-sum"},
                    {"ch_slug": "array-left-rotation"},
                    {"ch_slug": "two-sum"},
                ],
                "cursor": "older-page",
                "last_page": False,
            })

        client = HackerRankClient("session=cookie", opener=opener)
        observed, has_more = client.recent_challenges_probe("thanhnguyxn")

        self.assertEqual(observed, 2)
        self.assertTrue(has_more)
        self.assertEqual(len(urls), 1, "the optional probe must not drain cursor history")
        parsed = urlparse(urls[0])
        self.assertEqual(parsed.path, "/rest/hackers/thanhnguyxn/recent_challenges")
        self.assertEqual(
            parse_qs(parsed.query),
            {"limit": ["100"], "response_version": ["v2"]},
        )

    @patch("scripts.hackerrank_sync.sleep_for_api_slot")
    def test_recent_challenges_probe_marks_empty_first_page_with_cursor_unknown(self, _sleep):
        def opener(_request, timeout=30):
            return FakeResponse({
                "models": [],
                "cursor": "older-page",
                "last_page": False,
            })

        client = HackerRankClient("session=cookie", opener=opener)
        self.assertEqual(client.recent_challenges_probe("thanhnguyxn"), (None, True))

    @patch("scripts.hackerrank_sync.sleep_for_api_slot")
    def test_bulk_submissions_uses_observed_no_trailing_slash_endpoint_and_limit_10(self, _sleep):
        payloads = [
            {"models": [{"id": 123}], "total": 2},
            {"models": [{"id": 124}], "total": 2},
        ]
        requests = []

        def opener(request, timeout=30):
            requests.append(request)
            return FakeResponse(payloads.pop(0))

        client = HackerRankClient("session=cookie", opener=opener)
        records = client.submissions_for_contest("master")

        self.assertEqual([record["id"] for record in records], [123, 124])
        first = urlparse(requests[0].full_url)
        second = urlparse(requests[1].full_url)
        self.assertEqual(first.path, "/rest/contests/master/submissions")
        self.assertEqual(parse_qs(first.query), {"offset": ["0"], "limit": ["10"]})
        self.assertEqual(parse_qs(second.query), {"offset": ["1"], "limit": ["10"]})
        headers = {key.lower(): value for key, value in requests[0].header_items()}
        self.assertIn("chrome/124.0.0.0", headers["user-agent"].lower())
        self.assertEqual(headers["referer"], "https://www.hackerrank.com/submissions/all")


    @patch("scripts.hackerrank_sync.sleep_for_api_slot")
    def test_incomplete_pagination_fails_closed(self, _sleep):
        def opener(_request, timeout=30):
            return FakeResponse({"models": [], "total": 3})

        client = HackerRankClient("session=cookie", opener=opener)
        with self.assertRaisesRegex(HackerRankError, "before reported total"):
            client.fetch_all_offset_pages("/submissions", "submissions", page_size=2)

    @patch("scripts.hackerrank_sync.sleep_for_api_slot")
    def test_repeated_page_fails_closed(self, _sleep):
        def opener(_request, timeout=30):
            return FakeResponse({"models": [{"id": 1}], "total": 3})

        client = HackerRankClient("session=cookie", opener=opener)
        with self.assertRaisesRegex(HackerRankError, "repeated a page"):
            client.fetch_all_offset_pages("/submissions", "submissions", page_size=1)

    def test_identity_must_match_authenticated_user(self):
        self.assertTrue(
            submission_identity({"hacker_id": 123}, "123", "thanhnguyxn")
        )
        self.assertFalse(
            submission_identity({"hacker_id": 456}, "123", "thanhnguyxn")
        )
        self.assertTrue(
            submission_identity(
                {"hacker_username": "ThanhNguyxn"}, "123", "thanhnguyxn"
            )
        )
        with self.assertRaisesRegex(HackerRankError, "no owner identity"):
            submission_identity({"id": 1}, "123", "thanhnguyxn")

    def test_cookie_normalization_handles_raw_session_header_prefix_and_missing_session(self):
        # Raw _hrank_session value (no '=' and Rails base64 with '==--')
        header, diag = normalize_cookie_header("abc123tokenvalue")
        self.assertEqual(header, "_hrank_session=abc123tokenvalue")
        self.assertTrue(diag["has_hrank_session"])
        self.assertTrue(diag["auto_wrapped_session"])
        self.assertEqual(diag["cookie_count"], 1)

        rails_raw = "eyJzZXNzaW9uX2lkIjoiYWJjZGVmMTIzNDU2Nzg5MDEyMzQ1Njc4OTAxMjM0NTYifQ==--deadbeef"
        header, diag = normalize_cookie_header(rails_raw)
        self.assertEqual(header, f"_hrank_session={rails_raw}")
        self.assertTrue(diag["has_hrank_session"])
        self.assertTrue(diag["auto_wrapped_session"])

        # Leading 'Cookie:' prefix and quotes
        header, diag = normalize_cookie_header('Cookie: "_hrank_session=xyz; _ga=1"')
        self.assertEqual(header, "_hrank_session=xyz; _ga=1")
        self.assertTrue(diag["has_hrank_session"])
        self.assertFalse(diag["auto_wrapped_session"])
        self.assertEqual(diag["cookie_count"], 2)

        # document.cookie string missing HttpOnly _hrank_session
        header, diag = normalize_cookie_header("hackerrank_mixpanel_token=abc; _ga=123")
        self.assertEqual(header, "hackerrank_mixpanel_token=abc; _ga=123")
        self.assertFalse(diag["has_hrank_session"])
        self.assertFalse(diag["auto_wrapped_session"])
        self.assertEqual(diag["cookie_count"], 2)

    def test_slug_and_language_paths_are_safe_and_unique_by_submission_id(self):
        self.assertEqual(slugify("../../Algorithms / Arrays"), "algorithms-arrays")
        self.assertEqual(extension_for("C++ (GCC 11)"), ".cpp")
        self.assertEqual(extension_for("Python 3"), ".py")
        self.assertEqual(extension_for("pypy3"), ".py")
        self.assertEqual(extension_for("mysql"), ".sql")
        self.assertEqual(extension_for("oracle"), ".sql")
        self.assertEqual(extension_for("tsql"), ".sql")
        preview = {
            "id": 987654321,
            "language": "python3",
            "challenge": {"slug": "array-left-rotation"},
        }
        self.assertEqual(
            submission_path(preview, "master"),
            "platforms/hackerrank/master/array-left-rotation/987654321.py",
        )

    def test_original_timestamp_accepts_epoch_and_iso8601(self):
        self.assertEqual(
            submission_timestamp({"id": 1, "created_at": 1594567081}),
            "2020-07-12T15:18:01Z",
        )
        self.assertEqual(
            submission_timestamp(
                {"id": 2, "created_at": "2020-07-12T15:18:01.000Z"}
            ),
            "2020-07-12T15:18:01Z",
        )
        self.assertEqual(
            submission_timestamp(
                {
                    "id": 3,
                    "created_at_epoch": 0,
                    "created_at": "2020-07-12T15:18:01.000Z",
                }
            ),
            "2020-07-12T15:18:01Z",
        )
        with self.assertRaisesRegex(ValueError, "no original submission timestamp"):
            submission_timestamp({"id": 3})

    def test_existing_submission_ids_are_tree_based(self):
        repo = MagicMock()
        repo.get_git_ref.return_value.object.sha = "head"
        tree = repo.get_git_tree.return_value
        tree.truncated = False
        tree.tree = [
            MagicMock(
                type="blob",
                path="platforms/hackerrank/master/two-sum/123.cpp",
            ),
            MagicMock(
                type="blob",
                path="platforms/hackerrank/contest-x/array/456.py",
            ),
            MagicMock(
                type="blob",
                path="platforms/codeforces/contests/123.cpp",
            ),
        ]
        ids, paths = existing_submission_ids(repo, "main")
        self.assertEqual(ids, {"123", "456"})
        self.assertEqual(len(paths), 2)


    def test_github_retry_delay_handles_transient_server_errors(self):
        self.assertEqual(
            github_retry_delay(
                GithubException(500, {"message": "Internal Server Error"}, {}),
                attempt=3,
            ),
            20.0,
        )
        self.assertEqual(
            github_retry_delay(
                GithubException(503, {"message": "Service Unavailable"}, {"Retry-After": "17"}),
                attempt=1,
            ),
            17.0,
        )
        self.assertIsNone(
            github_retry_delay(
                GithubException(404, {"message": "Not Found"}, {}),
                attempt=1,
            )
        )

    @patch("scripts.hackerrank_sync.time.sleep")
    @patch("scripts.hackerrank_sync.wait_for_github_mutation_slot")
    def test_submission_commit_retries_github_500_when_ref_did_not_move(
        self, _wait, sleep
    ):
        repo = MagicMock()
        parent = repo.get_git_commit.return_value
        parent.tree = MagicMock()
        parent.sha = "parent-sha"
        repo.create_git_commit.return_value.sha = "new-sha"
        repo.get_git_ref.return_value.object.sha = "parent-sha"
        ref = MagicMock()
        ref.edit.side_effect = [
            GithubException(500, {"message": "Internal Server Error"}, {}),
            None,
        ]
        submission = {
            "id": 123,
            "created_at": 1594567081,
            "status": "Accepted",
            "language": "python3",
            "challenge": {"slug": "flipping-bits", "name": "Flipping bits"},
        }

        commit = commit_submission(
            repo=repo,
            ref=ref,
            parent=parent,
            path="platforms/hackerrank/master/flipping-bits/123.py",
            source="print('ok')\\n",
            submission=submission,
            contest_slug="master",
            state={"schema_version": 1, "username": "thanhnguyxn"},
        )

        self.assertEqual(commit.sha, "new-sha")
        self.assertEqual(ref.edit.call_count, 2)
        sleep.assert_called_once_with(5.0)

    @patch("scripts.hackerrank_sync.time.sleep")
    @patch("scripts.hackerrank_sync.wait_for_github_mutation_slot")
    def test_submission_commit_confirms_success_after_ambiguous_github_500(
        self, _wait, sleep
    ):
        repo = MagicMock()
        parent = repo.get_git_commit.return_value
        parent.tree = MagicMock()
        parent.sha = "parent-sha"
        created_commit = repo.create_git_commit.return_value
        created_commit.sha = "new-sha"
        repo.get_git_ref.return_value.object.sha = "new-sha"
        ref = MagicMock()
        ref.edit.side_effect = GithubException(
            500, {"message": "Internal Server Error"}, {}
        )
        submission = {
            "id": 123,
            "created_at": 1594567081,
            "status": "Accepted",
            "language": "python3",
            "challenge": {"slug": "flipping-bits", "name": "Flipping bits"},
        }

        commit = commit_submission(
            repo=repo,
            ref=ref,
            parent=parent,
            path="platforms/hackerrank/master/flipping-bits/123.py",
            source="print('ok')\\n",
            submission=submission,
            contest_slug="master",
            state={"schema_version": 1, "username": "thanhnguyxn"},
        )

        self.assertIs(commit, created_commit)
        ref.edit.assert_called_once_with("new-sha")
        sleep.assert_called_once_with(5.0)

    @patch("scripts.hackerrank_sync.wait_for_github_mutation_slot")
    def test_one_submission_commit_uses_original_time_and_atomic_state(self, _wait):
        repo = MagicMock()
        parent = repo.get_git_commit.return_value
        parent.tree = MagicMock()
        ref = MagicMock()
        repo.create_git_commit.return_value.sha = "new-sha"
        submission = {
            "id": 123,
            "created_at": 1594567081,
            "status": "Accepted",
            "language": "python3",
            "challenge": {"slug": "flipping-bits", "name": "Flipping bits"},
        }

        commit_submission(
            repo=repo,
            ref=ref,
            parent=parent,
            path="platforms/hackerrank/master/flipping-bits/123.py",
            source="print('ok')\n",
            submission=submission,
            contest_slug="master",
            state={"schema_version": 1, "username": "thanhnguyxn"},
        )

        args = repo.create_git_commit.call_args.args
        self.assertEqual(args[0], "[HackerRank] master - Flipping bits (submission 123)")
        self.assertEqual(args[3]._identity["name"], "RealThanhNguyxnn")
        self.assertEqual(args[3]._identity["date"], "2020-07-12T15:18:01Z")
        self.assertEqual(args[4]._identity["date"], "2020-07-12T15:18:01Z")
        entries = repo.create_git_tree.call_args.args[0]
        paths = {entry._identity["path"] for entry in entries}
        self.assertEqual(
            paths,
            {
                "platforms/hackerrank/master/flipping-bits/123.py",
                "metadata/hackerrank-sync.json",
            },
        )
        ref.edit.assert_called_once_with("new-sha")


if __name__ == "__main__":
    unittest.main()
