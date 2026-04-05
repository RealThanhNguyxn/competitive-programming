#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 676767677LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> b(n);
        for (int i = 0; i < n; ++i) cin >> b[i];

        vector<long long> cnt(m, 0), pref(m + 1, 0);
        for (int x : b) cnt[x]++;
        for (int t = 0; t < m; ++t) pref[t + 1] = pref[t] + cnt[t];
        // pref[t] = number of people with b < t

        long long ans = 1;
        bool ok = true;

        for (int i = 0; i < n; ++i) {
            int t = b[i];
            if (t == 0) continue; // must have a_i = 0, exactly 1 choice

            int mn = INT_MAX;
            if (i > 0) mn = min(mn, b[i - 1]);
            if (i + 1 < n) mn = min(mn, b[i + 1]);

            if (mn >= t) {
                ok = false;
                break;
            }

            if (mn == t - 1) {
                ans = (ans * pref[t]) % MOD;
            } else {
                // mn < t - 1
                ans = (ans * cnt[t - 1]) % MOD;
            }
        }

        cout << (ok ? ans : 0) << '\n';
    }

    return 0;
}