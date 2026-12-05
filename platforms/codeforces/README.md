# Codeforces

Accepted submissions are imported by the Competitive Programming Sync workflow.

## Layout

```text
contests/
└── <contest-id>-<contest-slug>/
    └── <problem-index>-<problem-slug>/
        └── <submission-id>.<extension>
```

Each Accepted submission is preserved as a separate file, including alternative solutions and language variants.

- Schedule: daily at 00:20 UTC
- Manual run: Actions → Competitive Programming Sync → Run workflow
- Sync state: `.cp-sync/state.json`; existing solution IDs are recognized from this directory.
- Setup: [../../docs/SYNC_SETUP.md](../../docs/SYNC_SETUP.md)

Submissions in active contests are deferred until a later run to avoid publishing code while a contest is in progress.
