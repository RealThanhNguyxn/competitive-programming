# Competitive Programming Archive

Solutions are synchronized by [Competitive Programming Sync](https://github.com/marketplace/actions/competitive-programming-sync). The workflow runs at **00:20 UTC** and can also be run manually from the **Actions** tab.

## One-time local import

Import existing SPOJ, VNOJ, or DMOJ submissions without setting up recurring sync. The [one-time local import guide](https://github.com/ThanhNguyxnOrg/cp-sync/blob/main/docs/judges.md#one-time-local-import) has setup steps and commands for Windows (PowerShell) and macOS/Linux (Bash).

SPOJ history and DMOJ source downloads can be challenged by Cloudflare even after sign-in. With an importer that supports interactive verification, complete any check yourself in the cp-sync browser tab if prompted. See [what to do if access is still blocked](docs/SYNC_SETUP.md#manual-archiving-for-blocked-judges).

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
| Kilonova | `platforms/kilonova/<problem-id>-<slug>/solution.<ext>` | Best Accepted solution per problem with accessible source. See [Kilonova setup](docs/SYNC_SETUP.md#kilonova). |
| Timus | `platforms/timus/<problem-id>-<slug>/solution.<ext>` | One best Accepted submission with accessible code per problem. See [Timus setup](docs/SYNC_SETUP.md#timus). |

Each saved submission gets its own commit with the original submission date for both the author and committer. The workflow adds a problem `README.md` when available and never replaces one that is already present.

Keep `.cp-sync/state.json` when deleting a solution. Submissions recorded there stay marked as synced. See [existing files and checkpoints](docs/SYNC_SETUP.md#existing-files-and-checkpoints) for how to re-sync one and the exception for legacy LeetCode files.

## Configuration

See [synchronization setup](docs/SYNC_SETUP.md) for the repository variables and secrets, steps to preview a run, and how the workflow avoids importing previously archived work. The workflow is in [`.github/workflows/cp-sync.yml`](.github/workflows/cp-sync.yml); base settings are in [`cp-sync.yml`](cp-sync.yml), and DMOJ and CodeChef use [`cp-sync-dmoj.yml`](cp-sync-dmoj.yml) and [`cp-sync-codechef.yml`](cp-sync-codechef.yml), respectively.
Kattis uses [`cp-sync-kattis.yml`](cp-sync-kattis.yml). Set `KATTIS_HANDLE` and use the `KATTIS_PASSWORD` secret for email login, or set `KATTIS_COOKIE` to use a signed-in browser session instead. The cookie takes precedence if both are set. The `.kattisrc` token cannot read submission history; see [Kattis setup](docs/SYNC_SETUP.md#kattis).
