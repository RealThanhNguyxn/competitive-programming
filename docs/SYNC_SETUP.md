# Synchronization setup

This repository normally follows the [Competitive Programming Sync action](https://github.com/marketplace/actions/competitive-programming-sync) at `@v1` so compatible patch updates are picked up automatically. The Kilonova step pins a commit with Kilonova support until that support is available at `@v1`. Keep the existing credentials in **Settings → Secrets and variables → Actions** on this repository; a fork does not inherit them. No separate GitHub token is needed.

| Judge | Repository variable | Repository secrets |
| --- | --- | --- |
| LeetCode | `LEETCODE_HANDLE`: the username on the LeetCode profile, not the display name. The old workflow did not need this variable. | `LEETCODE_SESSION` and `LEETCODE_CSRF_TOKEN`: the values of the `LEETCODE_SESSION` and `csrftoken` cookies from the same signed-in session. |
| Codeforces | `CF_HANDLE`: the handle from the Codeforces profile. | `CF_API_KEY` and `CF_API_SECRET`: obtain both from [API settings](https://codeforces.com/settings/api) for the account being archived. |
| HackerRank | `HR_USERNAME`: the community username, not the display name. | `HR_COOKIE`: the value of `_hrank_session` or the signed-in browser's full Cookie header value containing it. |
| DMOJ | `DMOJ_HANDLE`: username from the URL of the DMOJ account whose submissions you want to archive. | `DMOJ_TOKEN`: generate an API token in [Edit Profile](https://dmoj.ca/edit/profile/) and save the value without a `Bearer` prefix. Alternatively set `DMOJ_COOKIE` to the signed-in Cookie header value containing `sessionid`. A token takes precedence. |
| CodeChef | `CODECHEF_HANDLE`: the username in the submitting account's `https://www.codechef.com/users/<username>` URL. | `CODECHEF_COOKIE`: the full signed-in Cookie request header value from `www.codechef.com`. |
| Kattis | `KATTIS_HANDLE`: your Open Kattis username from `/users/<handle>`, not your display name. | `KATTIS_PASSWORD`: your Open Kattis password. Alternatively, set `KATTIS_COOKIE` to the signed-in `KattisSiteCookie` value or the full Cookie request header value. The cookie takes precedence. |
| Kilonova | `KILONOVA_HANDLE`: your username from the Kilonova profile URL (`/profile/<username>`). | `KILONOVA_SESSION`: only the value of the signed-in `kn-sessionid` cookie. |
| Timus (optional) | `TIMUS_HANDLE`: the numeric author ID in `author.aspx?id=...`, not the display name or full Judge ID. | `TIMUS_JUDGE_ID`: the full Judge ID including its two-letter suffix. `TIMUS_PASSWORD`: the password for that Timus account. No browser cookie is needed. |

See the [judge credential guide](https://github.com/ThanhNguyxnOrg/cp-sync/blob/v1/docs/judges.md#repository-variables-and-secrets) for steps to retrieve and rotate credentials. Never paste credentials into the configuration, workflow, or logs.

### DMOJ

DMOJ runs only in the existing `archive-self-hosted` job, after the GitHub-hosted job succeeds. Cloudflare blocked source downloads on the GitHub-hosted runner, so that job no longer attempts DMOJ. If `CP_SYNC_SELF_HOSTED` is unset or not `true`, DMOJ is skipped even when its credentials are configured.

1. Register an online self-hosted runner with the `cp-sync` label and authorized access to DMOJ, then set the repository Actions variable `CP_SYNC_SELF_HOSTED` to `true`. This also routes SPOJ and VNOJ to the self-hosted job. Self-hosting does not guarantee access to DMOJ.
2. Set `DMOJ_HANDLE` and `DMOJ_TOKEN` as described above. Run **Competitive Programming Sync** with **Preview without committing** checked and the migration and VNOJ verification inputs unchecked.
3. Check **Archive DMOJ submissions** in `archive-self-hosted` for the expected DMOJ path before running again with preview unchecked.

### CodeChef

1. Set the Actions variable `CODECHEF_HANDLE` to enable the CodeChef step in the daily workflow.
2. Sign in to that same CodeChef account and open one of its accepted submissions. In browser DevTools, reload the page and select the request to `www.codechef.com` under **Network**. Under **Headers → Request Headers**, copy only the full value of `Cookie` (all semicolon-separated `name=value` pairs) into the Actions secret `CODECHEF_COOKIE`. Do not include the `Cookie:` prefix or copy a response's `Set-Cookie` header. No password, API key, or separate cookie name is required.
3. To preview CodeChef, use the [existing daily workflow](../.github/workflows/cp-sync.yml) on `main` with **Preview without committing** and **Run only CodeChef** checked. Leave backfill and VNOJ verification unchecked. For a complete backfill, confirm the history coverage and that the preview found source for all solutions not already archived before unchecking preview. Keep **Run only CodeChef** checked.

The [CodeChef configuration](../cp-sync-codechef.yml) archives one best accepted solution per problem, plus the statement and its images when available. CodeChef may expose only part of the account's history in Recent Activity, so the adapter also checks practice and learning paths linked from the profile. Compare the log's **distinct accepted problems** with the profile's **Total Problems Solved**; candidate records can include multiple submissions for one problem. A preview lists only new or improved solutions with available source, not solutions already archived. If the counts disagree, check the coverage warning before running a write backfill: a profile solve may not have an accessible accepted submission.

The CodeChef-only preview can run independently of other judges. Write runs use the same queue so two jobs do not push to the archive branch at the same time.

### Kattis

Set `KATTIS_HANDLE` in Actions **Variables**. In Actions **Secrets**, set one of the following for that account:

- `KATTIS_PASSWORD`: your Open Kattis password, used with the [email login form](https://open.kattis.com/login/email). This is recommended for scheduled syncs because it does not depend on an expiring browser session.
- `KATTIS_COOKIE`: sign in to [Open Kattis](https://open.kattis.com/), then copy the `KattisSiteCookie` value from browser DevTools, or copy the full Cookie request header value for `open.kattis.com`. If both secrets are set, the workflow uses the cookie first. Refresh it when the session expires, or remove it to use the password.

The `.kattisrc` token can submit solutions but cannot read submission history. If you used the old setup, remove the `KATTIS_TOKEN` secret.

The [daily workflow](../.github/workflows/cp-sync.yml) runs **Archive Kattis submissions** only when `KATTIS_HANDLE` is set. [`cp-sync-kattis.yml`](../cp-sync-kattis.yml) enables best Accepted mode and writes statements when available. A problem folder under `platforms/kattis/` contains `solution.<ext>`, a `README.md` when the statement is available, and any downloaded statement images.

To preview Kattis, use the existing **Competitive Programming Sync** workflow with **Preview without committing** checked and **Run only CodeChef** unchecked. In the **Archive Kattis submissions** step, look for `Would archive platforms/kattis/...`. A green run with no such lines does not verify source access; check the step warnings. If login fails, verify the username and password belong to the same account, or refresh the cookie.

### Kilonova

1. Sign in at [kilonova.ro](https://kilonova.ro/) with the account whose submissions you want to archive. In the archive's [Actions variables](https://github.com/RealThanhNguyxn/competitive-programming/settings/variables/actions), set `KILONOVA_HANDLE` to the username from your profile URL (`/profile/<username>`).
2. While still signed in, open browser DevTools (**Application → Storage → Cookies → https://kilonova.ro** in Chrome or Edge; **Storage → Cookies** in Firefox). Find `kn-sessionid` and copy only its **Value** to the archive's [Actions secret](https://github.com/RealThanhNguyxn/competitive-programming/settings/secrets/actions) named `KILONOVA_SESSION`. Do not include `kn-sessionid=`, a full Cookie header, or the password. Replace the secret if the session expires.
3. Open [Competitive Programming Sync](https://github.com/RealThanhNguyxn/competitive-programming/actions/workflows/cp-sync.yml) → **Run workflow**, and choose the branch containing the Kilonova step. Leave **Preview without committing** checked and uncheck **Also run the existing archive layout and image backfill**, **Verify the VNOJ session username without writing**, and **Run only CodeChef**.
4. In **Archive Kilonova submissions**, look for `Would archive platforms/kilonova/...` for a known Accepted submission not yet archived. A green run with no matching paths does not verify source access; check the step warnings and make sure your account has an unarchived Accepted submission. Preview does not commit or push.

[`cp-sync-kilonova.yml`](../cp-sync-kilonova.yml) keeps one best Accepted solution per problem and writes the statement when available.

## Statement image backfill

The layout migration uses `statement_image_limit: unlimited` in [`cp-sync.yml`](../cp-sync.yml) to attempt all eligible existing statement images in one run instead of stopping at the action's default of 100 image requests. This setting requires an updated `cp-sync@v1` that supports `unlimited`. Other sync configurations keep their own limits.

Downloads are paced. The action saves supported raster images and validated SVGs in the problem's `images/` directory. Images the source blocks, or SVGs with scripts, event handlers, foreign objects, or external links, keep their original URLs.

## First run

1. Open **Actions → Competitive Programming Sync → Run workflow** and leave **Preview without committing** checked.
2. Inspect the relevant judge step (for DMOJ, **Archive DMOJ submissions**) for the expected paths and any authentication or source warnings. A successful run with zero matching submissions does not establish that every credential worked; there may be nothing new to import.
3. Run again with preview unchecked to enable writes for that run. The workflow also runs daily at **00:20 UTC** on the default branch (without preview). The built-in Actions token needs `contents: write` and must be allowed to push to the selected branch.

<a id="one-time-windows-import-for-spoj-and-vnoj"></a>

## One-time local import

Use this option to archive existing SPOJ, VNOJ, or DMOJ submissions without setting up a daily job or adding repository secrets. Install Python 3.11 or later and Git, and configure your Git author name and email. Replace the VNOJ and DMOJ username placeholders before running a command, and pass only the handles you want to import.

**Windows:** Install Python with the `py` launcher and use Git for Windows. In PowerShell:

```powershell
Invoke-WebRequest 'https://raw.githubusercontent.com/ThanhNguyxnOrg/cp-sync/v1/scripts/import-once.ps1' -OutFile import-once.ps1
powershell -ExecutionPolicy Bypass -File .\import-once.ps1 `
  -Archive RealThanhNguyxn/competitive-programming `
  -SpojHandle thanhnguyxn `
  -VnojHandle <vnoj-username> `
  -DmojHandle <dmoj-username>
```

**macOS or Linux:** In Bash:

```bash
curl -fsSLo import-once.sh https://raw.githubusercontent.com/ThanhNguyxnOrg/cp-sync/v1/scripts/import-once.sh
bash import-once.sh --archive RealThanhNguyxn/competitive-programming \
  --spoj-handle thanhnguyxn --vnoj-handle <vnoj-username> --dmoj-handle <dmoj-username>
```

SPOJ and VNOJ use dedicated local browser profiles. For DMOJ, enter your account's [API token](https://dmoj.ca/edit/profile/) at the masked prompt without the `Bearer` prefix. DMOJ uses only the token by default.

The scripts offer a browser menu when they detect installed Chrome or Edge in an interactive terminal. Press Enter for bundled Chromium, or append `-Browser msedge` (PowerShell) or `--browser msedge` (Bash) to choose Edge explicitly. Use `chrome` to choose Chrome. The script opens a dedicated cp-sync profile, not the profile you normally use; sign in there the first time. See [choosing a browser](https://github.com/ThanhNguyxnOrg/cp-sync/blob/main/docs/judges.md#choosing-a-browser-for-spoj-or-vnoj). To use a sign-in in a browser window you start yourself instead, launch Chrome or Edge with `--remote-debugging-port=9222` and a separate `--user-data-dir`, then append `-CdpUrl http://127.0.0.1:9222` (PowerShell) or `--cdp-url http://127.0.0.1:9222` (Bash); see [attaching to a browser you started](https://github.com/ThanhNguyxnOrg/cp-sync/blob/main/docs/judges.md#attaching-to-a-browser-you-started).

To opt DMOJ in, pass one of the browser or CDP flags explicitly in addition to the DMOJ handle. A browser picked from the menu applies only to SPOJ and VNOJ. When prompted, sign in at [DMOJ](https://dmoj.ca/accounts/login/) in the dedicated profile or the browser you started. The importer still uses your DMOJ API token. Use an importer and cp-sync version that both support DMOJ browser mode.

Both scripts work in a local clone, preview access, and ask before creating commits and publishing. They push only a `cp-sync/import-<yyyyMMdd-HHmmss>` branch and use authenticated GitHub CLI (`gh`) to open a pull request into `main`; otherwise, they print a link to open it yourself. Use `-NoPush` (PowerShell) or `--no-push` (Bash) to keep the commits local.

### Manual archiving for blocked judges

Even in a signed-in local browser, the importer can encounter a Cloudflare challenge or HTTP 403 on SPOJ history or DMOJ source pages. If your importer supports interactive verification, it waits briefly in the visible cp-sync tab. If prompted, complete the check yourself in that tab, then press Enter in the terminal. The importer does not solve challenges, and it defers work if the site still denies access. On DMOJ, listing submissions through the API does not guarantee access to source downloads.

If you can view your own submission on the judge's official site, copy it to `platforms/<judge>/<problem-folder>/solution.<ext>` on a new branch. Add a `README.md` with the title and official problem link, plus the statement if you can include it. Open a pull request into `main`; do not push directly to `main`.

## Optional daily runner for SPOJ and VNOJ

The [daily workflow](../.github/workflows/cp-sync.yml) can run these two judges on a self-hosted runner. This is separate from the one-time import. Leave the judge handle variables unset if you do not want recurring sync for either judge; with a handle set, the default route is GitHub-hosted.

For self-hosted scheduling, register an isolated runner with the `cp-sync` label, then set `CP_SYNC_SELF_HOSTED=true` in the archive's repository variables. Configure the handle and secret for each judge you want to enable: `SPOJ_HANDLE` / `SPOJ_COOKIE` or `VNOJ_HANDLE` / `VNOJ_COOKIE`. The self-hosted job waits for the hosted job and replaces its SPOJ/VNOJ steps, so they do not run twice. The current workflow uses these credentials; the upstream [`browser_profile` option](https://github.com/ThanhNguyxnOrg/cp-sync/blob/main/docs/judges.md#optional-browser-profile-for-spoj-and-vnoj-local-or-self-hosted) is opt-in and is not configured in the daily job.

Dispatch **Competitive Programming Sync** with **Preview without committing** checked and both **Also run the existing archive layout and image backfill** and **Verify the VNOJ session username without writing** unchecked. Check for a `Would archive platforms/<judge>/...` line in the self-hosted job before enabling writes. Do not run untrusted workflows on a self-hosted runner for this public repository. If the runner is offline, unset `CP_SYNC_SELF_HOSTED` to avoid queuing that job; if the judge still returns a challenge or HTTP 403, disable recurring sync for that judge and archive manually.

## Timus

The daily workflow skips **Archive Timus submissions** if `TIMUS_HANDLE` is unset. Keep the full Judge ID in the secret, not in the variable.

To check Timus without writing, run the existing **Competitive Programming Sync** workflow with `dry_run=true` (**Preview without committing**) and `run_migration=false` (uncheck **Also run the existing archive layout and image backfill**). Leave **Run only CodeChef** unchecked. In **Archive Timus submissions**, look for `Would archive platforms/timus/...` before enabling writes. A successful job or a zero count alone does not verify source access.

- `Timus rejected the Judge ID or password for source access`: check both Timus secrets against the account for the configured author ID.
- `Timus returned the authentication form after source login`: try opening the same submission's source on Timus; the form alone does not identify a bad password.
- `Timus returned an unexpected response format instead of raw source`: if the source opens on Timus, report the warning and submission link to [cp-sync](https://github.com/ThanhNguyxnOrg/cp-sync) without sharing secrets or downloaded source.

## Existing files and checkpoints

- LeetCode retains the existing problem folder and solution filename format. The last older `[LeetCode Archive Sync]` commit is the migration checkpoint for tracked solution files. A newer submission may update that file without rewriting history. Full checkout history is required to find the checkpoint.
- Codeforces and HackerRank legacy submission IDs were seeded in [`.cp-sync/state.json`](../.cp-sync/state.json) from the tracked solutions and their original Git author dates. The corresponding legacy `metadata/*.json` files contain counts, not the list of archived IDs.
- Keep `.cp-sync/state.json` tracked when deleting a solution. The same submission will not be committed again for the same judge, handle, and mode. To re-sync a deleted solution recorded in this file, remove its matching state entry and commit that change first. With current release `v1.0.1`, LeetCode files that predate cp-sync and have no state entry are only recognized while tracked; keep those files if you do not want them reimported.
- [`cp-sync.yml`](../cp-sync.yml) limits each judge to 150 new commits per run. Existing problem READMEs are preserved; new statements are best-effort.
- The old import scripts, their unit tests, and their metadata remain in the repository for reference. The **Validate Sync Code** workflow still compiles and tests the scripts, but no scheduled workflow runs the scripts or updates their metadata. Do not run the old importers against the same archive in parallel.
