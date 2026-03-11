#include <bits/stdc++.h>
using namespace std;

static long long ceil_div(long long a, long long b) {
    if (a >= 0) return (a + b - 1) / b;
    return a / b; // b > 0, C++ truncates toward 0, which is ceil for negative a
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> s(n - m + 1);
    for (auto &x : s) cin >> x;

    // Build w: a_i = x_{i mod m} + w_i
    vector<long long> w(n, 0);
    for (int i = 0; i < n - m; ++i) {
        w[i + m] = w[i] + (s[i + 1] - s[i]);
    }

    vector<vector<long long>> groups(m);
    for (int i = 0; i < n; ++i) groups[i % m].push_back(w[i]);

    int q;
    cin >> q;

    const int B = 800; // sqrt decomposition threshold

    if (m <= B) {
        // Small m: sparse table on each residue group
        int maxLen = (n + m - 1) / m;
        vector<int> lg(maxLen + 1, 0);
        for (int i = 2; i <= maxLen; ++i) lg[i] = lg[i >> 1] + 1;

        vector<vector<vector<long long>>> st(m);
        for (int c = 0; c < m; ++c) {
            int len = (int)groups[c].size();
            int K = lg[len] + 1;
            st[c].resize(K);
            st[c][0] = groups[c];
            for (int k = 1; k < K; ++k) {
                int span = 1 << k;
                int half = span >> 1;
                st[c][k].resize(len - span + 1);
                for (int i = 0; i + span <= len; ++i) {
                    st[c][k][i] = max(st[c][k - 1][i], st[c][k - 1][i + half]);
                }
            }
        }

        auto range_max = [&](int c, int l, int r) -> long long {
            int k = lg[r - l + 1];
            return max(st[c][k][l], st[c][k][r - (1 << k) + 1]);
        };

        while (q--) {
            int l, r;
            cin >> l >> r;
            --l; --r;

            if (r - l + 1 < m) {
                cout << "unbounded\n";
                continue;
            }

            int blockL = l / m, remL = l % m;
            int blockR = r / m, remR = r % m;

            long long sumY = 0;
            for (int c = 0; c < m; ++c) {
                int left = blockL + (c < remL);
                int right = blockR - (c > remR);
                sumY += range_max(c, left, right);
            }

            cout << ceil_div(s[0] + sumY, (long long)m) << '\n';
        }
    } else {
        // Large m: each group length K is small
        int K = (n + m - 1) / m; // max group length
        long long pairCount = 1LL * K * (K + 1) / 2;
        long long stride = m + 1LL;

        // pref[id * stride + t] = sum of maxima over residues [0, t)
        vector<long long> pref(pairCount * stride);

        auto pair_id = [&](int p0, int p1) -> long long {
            // 0 <= p0 <= p1 < K
            return 1LL * p0 * K - 1LL * p0 * (p0 - 1) / 2 + (p1 - p0);
        };

        vector<long long> cur(m, 0);

        for (int p0 = 0; p0 < K; ++p0) {
            for (int c = 0; c < m; ++c) {
                if (p0 < (int)groups[c].size()) cur[c] = groups[c][p0];
                else cur[c] = 0;
            }

            for (int p1 = p0; p1 < K; ++p1) {
                if (p1 > p0) {
                    for (int c = 0; c < m; ++c) {
                        if (p1 < (int)groups[c].size()) {
                            cur[c] = max(cur[c], groups[c][p1]);
                        }
                    }
                }

                long long base = pair_id(p0, p1) * stride;
                pref[base] = 0;
                for (int c = 0; c < m; ++c) {
                    pref[base + c + 1] = pref[base + c] + cur[c];
                }
            }
        }

        auto segsum = [&](int p0, int p1, int cl, int cr) -> long long {
            if (cl > cr) return 0;
            long long base = pair_id(p0, p1) * stride;
            return pref[base + cr + 1] - pref[base + cl];
        };

        while (q--) {
            int l, r;
            cin >> l >> r;
            --l; --r;

            if (r - l + 1 < m) {
                cout << "unbounded\n";
                continue;
            }

            int blockL = l / m, remL = l % m;
            int blockR = r / m, remR = r % m;

            long long sumY = 0;

            // For residue c:
            // left index  = blockL + (c < remL)
            // right index = blockR - (c > remR)
            if (remL <= remR) {
                sumY += segsum(blockL + 1, blockR, 0, remL - 1);
                sumY += segsum(blockL, blockR, remL, remR);
                sumY += segsum(blockL, blockR - 1, remR + 1, m - 1);
            } else {
                sumY += segsum(blockL + 1, blockR, 0, remR);
                sumY += segsum(blockL + 1, blockR - 1, remR + 1, remL - 1);
                sumY += segsum(blockL, blockR - 1, remL, m - 1);
            }

            cout << ceil_div(s[0] + sumY, (long long)m) << '\n';
        }
    }

    return 0;
}