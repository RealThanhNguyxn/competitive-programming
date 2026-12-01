# HackerRank

## Status: feasibility probe only

A read-only, manually triggered GitHub Actions probe is available in **Actions → HackerRank API Feasibility Probe**. It does not write solutions, create commits, or change the platform status to active.

### Required configuration

In **Settings → Secrets and variables → Actions** add:

| Type | Name | Value |
|---|---|---|
| Variable | `HR_USERNAME` | Exact HackerRank username |
| Secret | `HR_COOKIE` | Authenticated HackerRank cookie header value from your own signed-in session |

Never paste the cookie into chat, workflow inputs, source files, or logs. The workflow passes it only through the process environment. Use a fresh cookie if HackerRank returns HTTP 401/403; cookies expire and should be rotated if exposed.

### What the probe checks

1. Reads the community-documented `recent_challenges` endpoint with cursor pagination (bounded by the page limit).
2. For up to the selected number of challenge slugs, reads the challenge submissions list.
3. Attempts both known submission-detail endpoint forms.
4. Reports whether real source code, language, and a timestamp are available.
5. Runs without repository write permission and never archives or commits submission code.

The endpoint shapes are undocumented/internal and may change. A successful result proves access only for the sampled account and records; it does not prove complete historical coverage. A zero-source result exits non-zero. No placeholder source is ever generated.

### Promotion criteria

Do not implement scheduled sync until a live run confirms: solved-challenge discovery, stable submission IDs, Accepted verdicts, real source code, language, usable original timestamps, and repeatable pagination. Then design a separate importer with durable deduplication and one-commit-per-Accepted-submission semantics.
