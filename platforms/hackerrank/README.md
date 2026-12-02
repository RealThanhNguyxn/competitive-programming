# HackerRank

## Status: manual full/incremental importer implemented; live verification pending

The GitHub Actions workflow **HackerRank Daily Sync** supports a full initial backfill and idempotent incremental updates. Manual runs default to dry-run; a daily schedule at 03:00 UTC becomes active after the first real import starts:

- It probes only the first `recent_challenges` page as an optional sanity check; it deliberately does not drain the potentially long cursor history. The offset-paginated submissions feed, account-ownership checks, and per-submission detail requests are the archive source of truth.
- It fetches the observed bulk submissions history at `/rest/contests/master/submissions` with `offset` pagination (`limit=10`), filters records by the authenticated account's `hacker_id`, then fetches real source only for missing Accepted submission IDs.
- Other participated contests are attempted through the same bulk route but are skipped with a warning if that unverified route is unavailable.
- It keeps only Accepted submissions belonging to the configured HackerRank account.
- Each Accepted submission ID gets its own source file and timestamped Git commit.
- Existing submission IDs are skipped. Existing files are never overwritten.
- Missing source, timestamps, or required metadata are not marked as exported, so a later run retries them.
- A manual **dry run** scans history and reports how many files are missing without writing to GitHub.

The implementation uses HackerRank's observed, undocumented REST endpoints. The master bulk history route is documented from a sanitized real HAR capture in [HackSync's API notes](https://github.com/muhammadali382/hackersync/blob/main/docs/hackerrank-api-notes.md); that evidence is from one account/session and does not guarantee current access for every account. The first corrected live dry run must confirm the configured cookie, bulk list pagination, `hacker_id` ownership match, Accepted verdicts, and source-detail retrieval. If solved history is non-empty but the bulk feed is empty or does not match the account, the importer fails closed and does not mark initialization complete. Scheduled runs stay disabled until at least one real archive exists.

## Required configuration

In **Settings → Secrets and variables → Actions** add:

| Type | Name | Value |
|---|---|---|
| Variable | `HR_USERNAME` | `thanhnguyxn` |
| Secret | `HR_COOKIE` | Complete Cookie header value from your own signed-in HackerRank session |

Do not paste the cookie into chat, workflow inputs, source files, or logs. It is passed only through the process environment. Refresh it if HackerRank returns HTTP 401/403; rotate it if exposed.

## First run

1. Open **Actions → HackerRank Daily Sync**.
2. Select **Run workflow** on `main`.
3. Keep **Scan the complete history without creating commits** enabled.
4. Review the log for the discovered contests, account-owned records, Accepted count, and number of source files ready to import.
5. Only after the dry run is correct, run the workflow again with dry run disabled to create the historical archive. This starts the importer and activates the 03:00 UTC daily schedule; scheduled runs then perform incremental updates.

The first real import writes every missing Accepted submission. Later runs rescan the available history and only write submission IDs that are not already present in the repository tree. This makes an interrupted backfill safe to rerun. The bulk-list endpoint's scope is not fully documented, so the importer verifies every record's `hacker_id` and skips company/custom assessment records.

## Output layout

```text
platforms/hackerrank/
  master/<challenge-slug>/<submission-id>.<ext>
  <contest-slug>/<challenge-slug>/<submission-id>.<ext>
metadata/hackerrank-sync.json
```

Both the solution file and compact sync metadata are written atomically in the same commit. The Git author and committer dates use HackerRank's original `created_at` / `created_at_epoch` timestamp (UTC), where available.

## Limitations

- HackerRank's submission endpoints are undocumented/internal and may change without notice.
- The importer refuses to write if pagination is incomplete, the account profile has no stable ID, or a submission's owner cannot be verified.
- Submissions whose source code or original metadata cannot be retrieved are skipped and retried on a later run.
- The daily schedule begins after the first real import creates its initialization marker. It scans history again but downloads source only for submission IDs not already archived.
