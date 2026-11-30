# Codeforces Cloud Sync

This workflow imports Codeforces solutions directly from Codeforces to this repository.
It runs on GitHub-hosted runners: no browser extension, local computer, or separate GitHub PAT is required.

## What it syncs

- First run: scans the account's submission history and imports the **latest Accepted solution per problem**.
- Later runs: checks the account's submission history again and adds or updates a problem when a newer Accepted submission exists.
- Output: `codeforces/<contest-name>_<contest-id>/<index>_<problem-name>.<ext>`.
- State: `codeforces/pushed.json` tracks exported submission IDs so the import can resume safely.
- Schedule: daily at **01:30 UTC**. A manual run is available through GitHub Actions.

This intentionally keeps one latest Accepted source file per problem, not every failed attempt or every older Accepted resubmission.

## One-time setup

### 1. Generate Codeforces API credentials

Sign in to the Codeforces account you want to sync, then open:

<https://codeforces.com/settings/api>

Create an API key and copy both values:

- **Key** → GitHub Actions secret `CF_API_KEY`
- **Secret** → GitHub Actions secret `CF_API_SECRET`

The API key must belong to the same account as the handle below. Codeforces documents that `user.status` supports `includeSources`, and that source code is available only when requested for your own account.

### 2. Add GitHub Actions secrets

Open this repository:

**Settings → Secrets and variables → Actions → Secrets → New repository secret**

Create:

| Name | Value |
|---|---|
| `CF_API_KEY` | Codeforces API Key |
| `CF_API_SECRET` | Codeforces API Secret |

Do not commit these values or paste them into workflow files.

### 3. Add your Codeforces handle

Open:

**Settings → Secrets and variables → Actions → Variables → New repository variable**

Create:

| Name | Value |
|---|---|
| `CF_HANDLE` | Your exact Codeforces handle |

The handle is a public username, so it is stored as a repository variable rather than a secret.

### 4. Run the historical import

After the secrets and variable are saved, open:

**Actions → Codeforces Daily Sync → Run workflow**

The first run scans historical submissions. The API enforces a request limit, so accounts with large histories may take several minutes.

## GitHub token

The workflow uses the built-in `GITHUB_TOKEN` with `contents: write` to commit to this same repository. **Do not create a GitHub Personal Access Token for this setup.**

## Troubleshooting

- **Missing configuration:** verify both Codeforces secrets and the `CF_HANDLE` repository variable.
- **Authentication failed / invalid API signature:** regenerate the API key and secret while signed into the same Codeforces account as `CF_HANDLE`.
- **No source code returned:** Codeforces only returns source code through `includeSources` for the authenticated account's own handle.
- **Some sources unavailable:** those submissions are not marked as synced; the next run will retry them.
- **LeetCode and Codeforces writes:** both workflows share a GitHub Actions concurrency group to avoid concurrent commits to the same branch.
