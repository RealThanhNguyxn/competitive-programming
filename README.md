# Competitive Programming Archive

A single GitHub repository for solutions solved on coding platforms. Synchronization runs on GitHub-hosted runners, so it does not depend on a particular laptop, browser profile, or extension.

## Platforms

| Platform | Status | Cloud synchronization |
|---|---|---|
| [LeetCode](https://leetcode.com/) | Active | Daily historical + incremental sync |
| [Codeforces](https://codeforces.com/) | Active | Daily historical + incremental sync |
| [HackerRank](https://www.hackerrank.com/) | Implemented (verification pending) | Cookie-authenticated full/incremental importer |

## Repository layout

```text
.
├── platforms/
│   ├── leetcode/       # Managed by LeetCode Sync
│   ├── codeforces/     # Managed by Codeforces sync
│   │   └── contests/
│   └── hackerrank/     # Managed by HackerRank Sync
├── metadata/
│   └── codeforces-sync.json
├── scripts/
│   └── codeforces_sync.py
├── docs/
│   └── SYNC_SETUP.md
├── tests/
└── .github/workflows/
    ├── leetcode-sync.yml
    ├── codeforces-sync.yml
    └── validate-sync.yml
```

## Automatic schedule (UTC)

| Workflow | Schedule | Purpose |
|---|---:|---|
| LeetCode Daily Sync | 00:05 | Sync Accepted solutions |
| Codeforces Daily Sync | 01:30 | Import Accepted submissions and source code |
| HackerRank Daily Sync | 03:00 | Import Accepted submissions after initial archive is started |

Both workflows also support manual runs from the **Actions** tab. The workflows share a concurrency group so they do not write to the default branch at the same time.

## What gets archived

### LeetCode

The [joshcai/leetcode-sync](https://github.com/joshcai/leetcode-sync) action writes into `platforms/leetcode/`. The first run can import eligible previous Accepted submissions; later runs synchronize newly accepted work.

### Codeforces

The cloud importer uses the signed Codeforces API with `user.status` and `includeSources=true`. On its first run it scans the available submission history and exports Accepted submissions with source code. Future runs scan again and add only submissions whose source files are not already present.

**Every Accepted Codeforces submission gets its own Git commit.** Commit subjects identify the contest, problem, and submission ID. Both the Git author date and committer date use the original Codeforces `creationTimeSeconds` timestamp, not the time when GitHub Actions runs.

Every submission version is preserved separately:

```text
platforms/codeforces/
└── contests/
    └── 1234-codeforces-round-example/
        └── A-problem-name/
            ├── 123456789.cpp
            └── 123457001.py
```

This keeps alternative Accepted solutions and language variants instead of silently overwriting earlier versions. Failed submissions are not exported. Submissions from a contest that is still running are deferred to avoid publishing code during an active contest; they can be imported on a later run.

The Codeforces sync status is stored at `metadata/codeforces-sync.json`. Each submission commit writes its solution and the compact status snapshot atomically. The existing solution file itself is the idempotency marker, so interrupted historical imports can resume without a large per-submission ledger or duplicate commits.

The importer orders new submissions by their original submission time. It reads the branch ref and parent commit once, then reuses each newly created commit as the next parent; each submission therefore needs only three Git Data API writes (tree, commit, and branch update). The script pauses between writes to stay within the documented API limits. A large historical backfill can span multiple runs; rerunning is safe because already-committed solution files are detected from the repository tree.

## One-time setup

See **[docs/SYNC_SETUP.md](docs/SYNC_SETUP.md)**.

- LeetCode: keep the existing repository Actions secrets `LEETCODE_SESSION` and `LEETCODE_CSRF_TOKEN`.
- Codeforces: add Actions secrets `CF_API_KEY` and `CF_API_SECRET`, plus the Actions variable `CF_HANDLE`.
- Codeforces writes back to this repository using the built-in `GITHUB_TOKEN`; no separate GitHub PAT is needed.

## Manual synchronization

1. Open **Actions**.
2. Select **LeetCode Daily Sync** or **Codeforces Daily Sync**.
3. Select **Run workflow** on the default branch.

For Codeforces, configure its two secrets and handle variable before starting the first historical import.

## Reliability notes

- The Codeforces importer uses each unique submission ID in the generated filename to avoid duplicate exports.
- The repository tree is checked before syncing; a submission already committed is skipped, including after an interrupted run.
- A submission whose source code is unavailable is not marked as exported; the next run will retry it.
- The Codeforces API limits requests to one call per two seconds; the importer respects that limit.
- GitHub writes are paced because each individual submission requires its own Git commit.
- GitHub Actions schedules can start a little later than the exact cron minute.
- HackerRank uses observed, undocumented community REST endpoints; live behavior remains subject to upstream changes.
