import base64
import unittest

from scripts.codeforces_sync import (
    extension_for,
    slugify,
    source_from_submission,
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


if __name__ == "__main__":
    unittest.main()
