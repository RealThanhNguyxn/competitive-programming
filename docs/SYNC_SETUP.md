# Synchronization setup

This repository uses GitHub Actions only. No browser extension, local machine, VPS, or separate GitHub PAT is required for the active LeetCode and Codeforces workflows.

## 1. LeetCode

The LeetCode workflow remains based on [joshcai/leetcode-sync](https://github.com/joshcai/leetcode-sync), pinned to `v1.7`.

In the repository, open:

**Settings → Secrets and variables → Actions → Secrets**

Keep these existing secrets:

| Secret | Value |
|---|---|
| `LEETCODE_SESSION` | The `LEETCODE_SESSION` cookie from your signed-in LeetCode account |
| `LEETCODE_CSRF_TOKEN` | The `csrftoken` cookie from your signed-in LeetCode account |

Do not share these values or commit them to the repository. If LeetCode expires the session, update the secrets with fresh cookie values.

The workflow writes into `platforms/leetcode/`.

## 2. Codeforces

### Generate API credentials

Sign in to the Codeforces account whose submissions should be archived and open:

<https://codeforces.com/settings/api>

Create an API key. Save both values:

- **Key** → `CF_API_KEY`
- **Secret** → `CF_API_SECRET`

The credentials must belong to the same account as `CF_HANDLE`. Codeforces only returns source code through `includeSources=true` when the request is for the authenticated user's own submissions.

### Add Actions secrets

Open:

**Settings → Secrets and variables → Actions → Secrets → New repository secret**

Add:

| Secret | Value |
|---|---|
| `CF_API_KEY` | Codeforces API key |
| `CF_API_SECRET` | Codeforces API secret |

### Add the Codeforces handle

Open:

**Settings → Secrets and variables → Actions → Variables → New repository variable**

Add:

| Variable | Value |
|---|---|
| `CF_HANDLE` | Your exact Codeforces handle |

The handle is public account metadata, so it is stored as a repository variable rather than a secret.

### Run the first historical import

After adding the secrets and variable:

1. Open **Actions**.
2. Select **Codeforces Daily Sync**.
3. Select **Run workflow** on `main`.

The first run pages through the available submission history. It exports Accepted submissions with accessible source code into `platforms/codeforces/contests/`.

**Each Accepted submission is committed separately.** The commit message includes the contest, problem, and submission ID. Both the Git author date and committer date are set to the original Codeforces `creationTimeSeconds` value (UTC), rather than the workflow execution time.

Later runs scan for new submission IDs and export newly accepted solutions. The current Codeforces workflow is scheduled for **01:30 UTC daily**.

A historical backfill may take substantially longer than a normal daily run because GitHub receives one commit per submission. Each submission requires three Git Data API writes. The importer reads the initial branch ref and parent commit once, then reuses the new commit as the next parent instead of making two additional read requests per submission. GitHub documents a general limit of 500 content-generating requests per hour. The script spaces writes by at least 7.3 seconds and the workflow is allowed up to six hours. A very large history may therefore span multiple runs. If a run is interrupted, rerunning it is safe: the script checks the repository tree and skips files already committed.

### GitHub write permission

The workflow declares `permissions: contents: write` and uses the built-in `GITHUB_TOKEN` to commit to this same repository. No GitHub Personal Access Token is required.

## 3. Folder ownership

| Path | Owner |
|---|---|
| `platforms/leetcode/` | LeetCode Sync action |
| `platforms/codeforces/` | Codeforces sync script |
| `metadata/codeforces-sync.json` | Codeforces sync script |
| `platforms/hackerrank/` | Reserved; no active sync yet |

Avoid manually editing generated solution files unless you are comfortable with the next sync adding new versions alongside them.

## 4. Troubleshooting

### Codeforces: missing configuration

Check that both secrets exist and that `CF_HANDLE` is set under Actions Variables.

### Codeforces: invalid API signature

Regenerate the API key and secret while signed into the same Codeforces account as `CF_HANDLE`. Do not add whitespace around either value.

### Codeforces: source code unavailable

Confirm that the API credentials belong to the same account as the handle. Submissions with unavailable source are skipped and not added to the repository, so the next daily run can retry them.

### LeetCode: authentication failure

Refresh `LEETCODE_SESSION` and `LEETCODE_CSRF_TOKEN` from the same signed-in LeetCode browser session.

### Concurrent commits

The two sync workflows share a GitHub Actions concurrency group. If one workflow is running, the other waits rather than racing to update the same branch.
