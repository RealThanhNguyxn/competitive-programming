#include <bits/stdc++.h>
using namespace std;

static const long long NEG_INF = (long long)-4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        int N = n * m;

        vector<long long> a(N);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cin >> a[i * m + j];
            }
        }

        // f: best from start to cell (inclusive)
        vector<long long> f(N, NEG_INF);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int idx = i * m + j;
                long long bestPrev = NEG_INF;
                if (i == 0 && j == 0) bestPrev = 0;
                if (i > 0) bestPrev = max(bestPrev, f[(i - 1) * m + j]);
                if (j > 0) bestPrev = max(bestPrev, f[i * m + (j - 1)]);
                f[idx] = bestPrev + a[idx];
            }
        }

        // g: best from cell to end (inclusive)
        vector<long long> g(N, NEG_INF);
        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                int idx = i * m + j;
                long long bestNext = NEG_INF;
                if (i == n - 1 && j == m - 1) bestNext = 0;
                if (i + 1 < n) bestNext = max(bestNext, g[(i + 1) * m + j]);
                if (j + 1 < m) bestNext = max(bestNext, g[i * m + (j + 1)]);
                g[idx] = bestNext + a[idx];
            }
        }

        int D = (n - 1) + (m - 1);          // max (i+j) in 0-based
        int diagCount = D + 1;

        // For each diagonal: store top1 and top2 of val, allowing top2 == top1 if duplicates exist
        vector<long long> top1(diagCount, NEG_INF), top2(diagCount, NEG_INF);

        auto upd = [&](int d, long long v) {
            if (v > top1[d]) {
                top2[d] = top1[d];
                top1[d] = v;
            } else if (v == top1[d]) {
                top2[d] = top1[d]; // duplicate of best exists
            } else if (v > top2[d]) {
                top2[d] = v;
            }
        };

        vector<long long> val(N);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int idx = i * m + j;
                int d = i + j;
                val[idx] = f[idx] + g[idx] - a[idx];
                upd(d, val[idx]);
            }
        }

        long long ans = (long long)4e18;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int idx = i * m + j;
                int d = i + j;

                long long bestWithout = (val[idx] == top1[d] ? top2[d] : top1[d]);
                long long bestWithFlip = val[idx] - 2LL * a[idx];

                long long michel = max(bestWithout, bestWithFlip);
                ans = min(ans, michel);
            }
        }

        cout << ans << "\n";
    }
    return 0;
}
