import base64
import unittest
from unittest.mock import MagicMock, patch

from scripts.codeforces_sync import (
    commit_submission,
    extension_for,
    get_branch_parent,
    slugify,
    source_from_submission,
    submission_commit_date,
    submission_commit_message,
    submission_path,
)


class CodeforcesSyncTests(unittest.TestCase):
    def test_slugify_creates_safe_path_component(self):
        self.assertEqual(slugify("Codeforces Round #900 (Div. 3)"), "codeforces-round-900-div-3")
        self.assertEqual(slugify("../../A/B"), "a-b")
        self.assertEqual(slugify(""), "unknown")

    def test_extension_mapping(self):
        self.assertEqual(extension_for("GNU C++20 (64)"), ".cpp")
        self.assertEqual(extension_for("Python 3"), ".py")
        self.assertEqual(extension_for("GNU C11"), ".c")
        self.assertEqual(extension_for("Unknown Language"), ".txt")

    def test_source_code_plain_text(self):
        source = "int main() { return 0; }"
        self.assertEqual(source_from_submission({"sourceCode": source}), source)

    def test_source_code_base64(self):
        source = "print('accepted')"
        encoded = base64.b64encode(source.encode("utf-8")).decode("ascii")
        self.assertEqual(source_from_submission({"sourceBase64": encoded}), source)

    def test_missing_source_returns_none(self):
        self.assertIsNone(source_from_submission({}))

    def test_get_branch_parent_reads_current_ref_and_commit(self):
        repo = MagicMock()
        ref = repo.get_git_ref.return_value
        ref.object.sha = "parent-sha"
        parent = repo.get_git_commit.return_value

        actual_ref, actual_parent = get_branch_parent(repo, "main")

        self.assertIs(actual_ref, ref)
        self.assertIs(actual_parent, parent)
        repo.get_git_ref.assert_called_once_with("heads/main")
        repo.get_git_commit.assert_called_once_with("parent-sha")

    def test_submission_timestamp_is_original_utc_time(self):
        submission = {"id": 123, "creationTimeSeconds": 1700000000}
        self.assertEqual(
            submission_commit_date(submission),
            "2023-11-14T22:13:20Z",
        )

    def test_invalid_submission_timestamp_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "creationTimeSeconds"):
            submission_commit_date({"id": 123, "creationTimeSeconds": None})

    def test_submission_path_is_namespaced_and_unique(self):
        submission = {
            "id": 123456789,
            "contestId": 1900,
            "programmingLanguage": "GNU C++20 (64)",
            "problem": {
                "contestId": 1900,
                "index": "A",
                "name": "Cover in Water",
            },
        }
        path = submission_path(
            submission,
            {1900: {"id": 1900, "name": "Codeforces Round 900"}},
        )
        self.assertEqual(
            path,
            "platforms/codeforces/contests/1900-codeforces-round-900/"
            "A-cover-in-water/123456789.cpp",
        )

    def test_commit_message_identifies_contest_problem_and_submission(self):
        submission = {
            "id": 123456789,
            "contestId": 1900,
            "problem": {"index": "A", "name": "Cover in Water"},
        }
        self.assertEqual(
            submission_commit_message(
                submission,
                {1900: {"name": "Codeforces Round 900"}},
            ),
            "[Codeforces] Codeforces Round 900 - A. Cover in Water "
            "(submission 123456789)",
        )

    @patch("scripts.codeforces_sync.wait_for_github_mutation_slot")
    def test_one_commit_uses_original_date_and_one_submission_file(self, _wait):
        repo = MagicMock()
        ref = repo.get_git_ref.return_value
        ref.object.sha = "parent-sha"
        parent = repo.get_git_commit.return_value
        parent.tree = MagicMock()
        commit = repo.create_git_commit.return_value
        commit.sha = "new-sha"

        submission = {
            "id": 123456789,
            "creationTimeSeconds": 1700000000,
            "contestId": 1900,
            "programmingLanguage": "GNU C++20 (64)",
            "problem": {
                "contestId": 1900,
                "index": "A",
                "name": "Cover in Water",
            },
        }
        contests = {1900: {"name": "Codeforces Round 900"}}
        path = submission_path(submission, contests)

        commit_submission(
            repo=repo,
            branch="main",
            ref=ref,
            parent=parent,
            path=path,
            source="int main() {}",
            submission=submission,
            state={"schema_version": 2, "exported_submission_count": 1},
            contests=contests,
        )

        args = repo.create_git_commit.call_args.args
        self.assertEqual(args[0], submission_commit_message(submission, contests))
        self.assertEqual(args[3]._identity["name"], "RealThanhNguyxnn")
        self.assertEqual(args[3]._identity["date"], "2023-11-14T22:13:20Z")
        self.assertEqual(args[4]._identity["date"], "2023-11-14T22:13:20Z")

        tree_entries = repo.create_git_tree.call_args.args[0]
        paths = {entry._identity["path"] for entry in tree_entries}
        self.assertEqual(paths, {path, "metadata/codeforces-sync.json"})
        ref.edit.assert_called_once_with("new-sha")
        repo.get_git_ref.assert_not_called()
        repo.get_git_commit.assert_not_called()


if __name__ == "__main__":
    unittest.main()
