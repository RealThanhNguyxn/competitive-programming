# Codeforces

Accepted submissions are imported by the Codeforces Daily Sync workflow.

## Layout

```text
contests/
└── <contest-id>-<contest-slug>/
    └── <problem-index>-<problem-slug>/
        └── <submission-id>.<extension>
```

Each Accepted submission is preserved as a separate file, including alternative solutions and language variants.

- Schedule: daily at 01:30 UTC
- Manual run: Actions → Codeforces Daily Sync → Run workflow
- Export ledger: `metadata/codeforces-sync.json`
- Setup: [../../docs/SYNC_SETUP.md](../../docs/SYNC_SETUP.md)

Submissions in active contests are deferred until a later run to avoid publishing code while a contest is in progress.
