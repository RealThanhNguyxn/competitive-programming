#include <bits/stdc++.h>
using namespace std;

// memo[i][j] = -1 if S(i) < S(j), +1 if S(i) > S(j), 0 if unknown
static vector<vector<int>> memo_cmp;

int ask(int i, int j) {
    if (memo_cmp[i][j] != 0) return memo_cmp[i][j];

    cout << "query " << i << ' ' << j << '\n' << flush;

    string resp;
    if (!(cin >> resp)) exit(0);

    int res = (resp == "first" ? -1 : 1);
    memo_cmp[i][j] = res;
    memo_cmp[j][i] = -res;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    memo_cmp.assign(n + 2, vector<int>(n + 2, 0));

    // Current sorted suffixes among {cur, cur+1, ..., n}
    vector<int> p = {n};

    // rk[x] = rank of suffix S(x) in current order, 1-based.
    // rk[n+1] = 0 = empty suffix sentinel.
    vector<int> rk(n + 2, 0);
    rk[n] = 1;
    rk[n + 1] = 0;

    for (int i = n - 1; i >= 1; --i) {
        int m = (int)p.size();

        // Build blocks separated by splitting positions.
        vector<pair<int, int>> blocks;
        int L = 0;
        for (int t = 0; t + 1 < m; ++t) {
            if (rk[p[t] + 1] > rk[p[t + 1] + 1]) {
                blocks.push_back({L, t});
                L = t + 1;
            }
        }
        blocks.push_back({L, m - 1});

        // For each block, find representative:
        // last index y in that block with rk[p[y] + 1] < rk[i + 1].
        // If none exists, use (block_left - 1).
        vector<int> rep(blocks.size());
        int want = rk[i + 1];

        for (int b = 0; b < (int)blocks.size(); ++b) {
            int l = blocks[b].first;
            int r = blocks[b].second;
            int lo = l, hi = r, ans = l - 1;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                if (rk[p[mid] + 1] < want) {
                    ans = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }
            rep[b] = ans;
        }

        // Binary search over blocks using representatives.
        // Find the last block whose representative suffix is < S(i).
        int lo = 0, hi = (int)rep.size() - 1, best_block = -1;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            int y = rep[mid];

            bool ok = (y == -1 ? true : ask(p[y], i) == -1);
            if (ok) {
                best_block = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }

        int pred = (best_block == -1 ? -1 : rep[best_block]);

        // Usually we can place S(i) immediately after pred.
        // If that fails, a new split appeared, so do full binary search.
        int pos;
        bool ok;

        if (pred == -1) {
            pos = 0;
            ok = (ask(i, p[0]) == -1);
        } else if (pred == m - 1) {
            pos = m;
            ok = (ask(p[m - 1], i) == -1);
        } else {
            pos = pred + 1;
            ok = (ask(i, p[pred + 1]) == -1);
        }

        if (!ok) {
            int l = 0, r = m - 1, ans = -1;
            while (l <= r) {
                int mid = (l + r) >> 1;
                if (ask(p[mid], i) == -1) {
                    ans = mid;
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
            pos = ans + 1;
        }

        p.insert(p.begin() + pos, i);

        for (int t = 0; t < (int)p.size(); ++t) {
            rk[p[t]] = t + 1;
        }
    }

    cout << "answer";
    for (int x : p) cout << ' ' << x;
    cout << '\n' << flush;

    return 0;
}