import unittest

from scripts.hackerrank_probe import extract_items, find_cursor, summarize


class FakeClient:
    def __init__(self):
        self.detail_calls = []

    def submissions(self, slug):
        return [{"id": 123, "status": "Accepted", "language": "cpp"}]

    def submission_detail(self, slug, submission_id):
        self.detail_calls.append((slug, submission_id))
        return {
            "code": "int main() {}",
            "language": "cpp",
            "created_at": "2026-01-01T00:00:00Z",
        }


class ProbeTests(unittest.TestCase):
    def test_extract_items_shapes(self):
        self.assertEqual(extract_items({"models": [{"id": 1}]}), [{"id": 1}])
        self.assertEqual(
            extract_items({"data": {"results": [{"slug": "x"}]}}),
            [{"slug": "x"}],
        )
        self.assertEqual(extract_items([]), [])

    def test_cursor_discovery(self):
        self.assertEqual(find_cursor({"meta": {"next_cursor": "abc"}}), "abc")
        self.assertIsNone(find_cursor({"models": []}))

    def test_summary_requires_real_source_and_reports_metadata(self):
        client = FakeClient()
        report = summarize("sample", [{"slug": "two-sum", "name": "Two Sum"}], client, 5)
        self.assertEqual(report["source_code_found"], 1)
        self.assertEqual(report["submission_detail_ok"], 1)
        self.assertEqual(report["challenge_samples"][0]["language"], "cpp")
        self.assertTrue(report["challenge_samples"][0]["timestamp_available"])
        self.assertEqual(client.detail_calls, [("two-sum", "123")])

    def test_no_source_is_not_counted_as_success(self):
        class NoCode(FakeClient):
            def submission_detail(self, slug, submission_id):
                return {"language": "python"}

        report = summarize("sample", [{"slug": "x"}], NoCode(), 5)
        self.assertEqual(report["source_code_found"], 0)
        self.assertTrue(
            any("No real source code" in item for item in report["limitations"])
        )


if __name__ == "__main__":
    unittest.main()
