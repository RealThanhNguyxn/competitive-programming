# HackerRank

## Status: manual full/incremental importer implemented; live verification pending

The GitHub Actions workflow **HackerRank Daily Sync** supports a full initial backfill and idempotent incremental updates. Manual runs default to dry-run; a daily schedule at 03:00 UTC becomes active after the first real import starts:

- It discovers solved Practice (`master`) challenges from the account's cursor-paginated `recent_challenges` history.
- For other participated contests, it first lists that contest's challenges; it then paginates each challenge's own submissions endpoint until the reported total is reached.
- It keeps only Accepted submissions belonging to the configured HackerRank account.
- Each Accepted submission ID gets its own source file and timestamped Git commit.
- Existing submission IDs are skipped. Existing files are never overwritten.
- Missing source, timestamps, or required metadata are not marked as exported, so a later run retries them.
- A manual **dry run** scans history and reports how many files are missing without writing to GitHub.

The implementation uses HackerRank's observed, undocumented REST endpoints. Submission discovery is challenge-scoped; the contest-wide `/submissions/` route returned empty pages in the first live account run and is not used. The first corrected live dry run must still confirm that the account cookie, history pagination, ownership fields, and response shapes work before the archive can be considered verified. Scheduled runs safely no-op until the initial import writes its initialization marker.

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

The first real import writes every missing Accepted submission. Later runs rescan the available history and only write submission IDs that are not already present in the repository tree. This makes an interrupted backfill safe to rerun.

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
