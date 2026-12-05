# Synchronization setup

This repository follows the [Competitive Programming Sync action](https://github.com/marketplace/actions/competitive-programming-sync) at `@v1` so compatible patch updates are picked up automatically. Keep the existing credentials in **Settings → Secrets and variables → Actions** on this repository; a fork does not inherit them. No separate GitHub token is needed.

| Judge | Repository variable | Repository secrets |
| --- | --- | --- |
| LeetCode | `LEETCODE_HANDLE`: the username on the LeetCode profile, not the display name. The old workflow did not need this variable. | `LEETCODE_SESSION` and `LEETCODE_CSRF_TOKEN`: the values of the `LEETCODE_SESSION` and `csrftoken` cookies from the same signed-in session. |
| Codeforces | `CF_HANDLE`: the handle from the Codeforces profile. | `CF_API_KEY` and `CF_API_SECRET`: obtain both from [API settings](https://codeforces.com/settings/api) for the account being archived. |
| HackerRank | `HR_USERNAME`: the community username, not the display name. | `HR_COOKIE`: the value of `_hrank_session` or the signed-in browser's full Cookie header value containing it. |
| DMOJ | `DMOJ_HANDLE`: username from the URL of the DMOJ account whose submissions you want to archive. | `DMOJ_TOKEN`: generate an API token in [Edit Profile](https://dmoj.ca/edit/profile/) and save the value without a `Bearer` prefix. Alternatively set `DMOJ_COOKIE` to the signed-in Cookie header value containing `sessionid`. A token takes precedence. |
| CodeChef | `CODECHEF_HANDLE`: the username in the submitting account's `https://www.codechef.com/users/<username>` URL. | `CODECHEF_COOKIE`: the full signed-in Cookie request header value from `www.codechef.com`. |

See the [judge credential guide](https://github.com/ThanhNguyxnOrg/cp-sync/blob/v1/docs/judges.md#repository-variables-and-secrets) for steps to retrieve and rotate credentials. Never paste credentials into the configuration, workflow, or logs.

### DMOJ

DMOJ runs only in the existing `archive-self-hosted` job, after the GitHub-hosted job succeeds. Cloudflare blocked source downloads on the GitHub-hosted runner, so that job no longer attempts DMOJ. If `CP_SYNC_SELF_HOSTED` is unset or not `true`, DMOJ is skipped even when its credentials are configured.

1. Register an online self-hosted runner with the `cp-sync` label and authorized access to DMOJ, then set the repository Actions variable `CP_SYNC_SELF_HOSTED` to `true`. This also routes SPOJ and VNOJ to the self-hosted job. Self-hosting does not guarantee access to DMOJ.
2. Set `DMOJ_HANDLE` and `DMOJ_TOKEN` as described above. Run **Competitive Programming Sync** with **Preview without committing** checked and the migration and VNOJ verification inputs unchecked.
3. Check **Archive DMOJ submissions** in `archive-self-hosted` for the expected DMOJ path before running again with preview unchecked.

### CodeChef

1. Set the Actions variable `CODECHEF_HANDLE` to enable the CodeChef step in the daily workflow.
2. Sign in to that same CodeChef account and open one of its accepted submissions. In browser DevTools, reload the page and select the request to `www.codechef.com` under **Network**. Under **Headers → Request Headers**, copy only the full value of `Cookie` (all semicolon-separated `name=value` pairs) into the Actions secret `CODECHEF_COOKIE`. Do not include the `Cookie:` prefix or copy a response's `Set-Cookie` header. No password, API key, or separate cookie name is required.
3. To preview CodeChef, use the [existing daily workflow](../.github/workflows/cp-sync.yml) on `main` with **Preview without committing** and **Run only CodeChef** checked. Leave backfill and VNOJ verification unchecked. Check **Archive CodeChef submissions** for candidate and source counts. Once the preview shows a submission it would archive, run again with preview unchecked and keep **Run only CodeChef** checked.

The [CodeChef configuration](../cp-sync-codechef.yml) archives one best accepted solution per problem, plus the statement and its images when available. CodeChef may expose only part of the account's history in Recent Activity.

The CodeChef-only preview can run independently of other judges. Write runs use the same queue so two jobs do not push to the archive branch at the same time.

## First run

1. Open **Actions → Competitive Programming Sync → Run workflow** and leave **Preview without committing** checked.
2. Inspect the relevant judge step (for DMOJ, **Archive DMOJ submissions**) for the expected paths and any authentication or source warnings. A successful run with zero matching submissions does not establish that every credential worked; there may be nothing new to import.
3. Run again with preview unchecked to enable writes for that run. The workflow also runs daily at **00:20 UTC** on the default branch (without preview). The built-in Actions token needs `contents: write` and must be allowed to push to the selected branch.

## Existing files and checkpoints

- LeetCode retains the existing problem folder and solution filename format. The last older `[LeetCode Archive Sync]` commit is the migration checkpoint for tracked solution files. A newer submission may update that file without rewriting history. Full checkout history is required to find the checkpoint.
- Codeforces and HackerRank legacy submission IDs were seeded in [`.cp-sync/state.json`](../.cp-sync/state.json) from the tracked solutions and their original Git author dates. The corresponding legacy `metadata/*.json` files contain counts, not the list of archived IDs.
- Keep `.cp-sync/state.json` tracked when deleting a solution. The same submission will not be committed again for the same judge, handle, and mode. To re-sync a deleted solution recorded in this file, remove its matching state entry and commit that change first. With current release `v1.0.1`, LeetCode files that predate cp-sync and have no state entry are only recognized while tracked; keep those files if you do not want them reimported.
- [`cp-sync.yml`](../cp-sync.yml) limits each judge to 150 new commits per run. Existing problem READMEs are preserved; new statements are best-effort.
- The old import scripts, their unit tests, and their metadata remain in the repository for reference. The **Validate Sync Code** workflow still compiles and tests the scripts, but no scheduled workflow runs the scripts or updates their metadata. Do not run the old importers against the same archive in parallel.
