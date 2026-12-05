# Competitive Programming Archive

Solutions are synchronized by [Competitive Programming Sync](https://github.com/marketplace/actions/competitive-programming-sync). The workflow runs at **00:20 UTC** and can also be run manually from the **Actions** tab.

For SPOJ and VNOJ, use the [one-time Windows import](docs/SYNC_SETUP.md#one-time-windows-import-for-spoj-and-vnoj) to add existing submissions without recurring sync. The script previews the import and publishes it through a pull request, not a direct push to `main`. A [self-hosted daily job](docs/SYNC_SETUP.md#optional-daily-runner-for-spoj-and-vnoj) is also available as an opt-in.

## Archive layout

| Platform | Solution path | What is kept |
| --- | --- | --- |
| LeetCode | `platforms/leetcode/<problem-number>-<slug>/solution.<ext>` | Latest Accepted solution per language. |
| Codeforces | `platforms/codeforces/contests/<contest-id>-<slug>/<index>-<slug>/<submission-id>.<ext>` | All Accepted submissions with accessible code. |
| HackerRank | `platforms/hackerrank/<contest>/<challenge>/<submission-id>.<ext>` | All Accepted submissions with accessible code from Practice and ProjectEuler. |
| DMOJ | `platforms/dmoj/<problem-code>-<slug>/solution.<ext>` | Best Accepted submission per problem, with a Markdown statement. |
| CodeChef | `platforms/codechef/<problem-code>-<slug>/solution.<ext>` | Best Accepted submission with accessible code for each problem. |
| SPOJ | `platforms/spoj/<problem-folder>/solution.<ext>` | One best Accepted solution per problem when source is accessible. |
| VNOJ | `platforms/vnoj/<problem-folder>/solution.<ext>` | One best Accepted solution per problem when source is accessible. |
| Kattis | `platforms/kattis/<problem-folder>/solution.<ext>` | Best Accepted solution per problem, with a single accessible source file. |
| Timus | `platforms/timus/<problem-id>-<slug>/solution.<ext>` | One best Accepted submission with accessible code per problem. See [Timus setup](docs/SYNC_SETUP.md#timus). |

Each saved submission gets its own commit with the original submission date for both the author and committer. The workflow adds a problem `README.md` when available and never replaces one that is already present.

Keep `.cp-sync/state.json` when deleting a solution. Submissions recorded there stay marked as synced. See [existing files and checkpoints](docs/SYNC_SETUP.md#existing-files-and-checkpoints) for how to re-sync one and the exception for legacy LeetCode files.

## Configuration

See [synchronization setup](docs/SYNC_SETUP.md) for the repository variables and secrets, steps to preview a run, and how the workflow avoids importing previously archived work. The workflow is in [`.github/workflows/cp-sync.yml`](.github/workflows/cp-sync.yml); base settings are in [`cp-sync.yml`](cp-sync.yml), and DMOJ and CodeChef use [`cp-sync-dmoj.yml`](cp-sync-dmoj.yml) and [`cp-sync-codechef.yml`](cp-sync-codechef.yml), respectively.
Kattis uses [`cp-sync-kattis.yml`](cp-sync-kattis.yml).
