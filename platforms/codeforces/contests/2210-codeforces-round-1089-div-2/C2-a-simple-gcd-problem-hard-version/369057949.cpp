#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
static const long long NEG = -(1LL << 60);

long long safe_lcm(long long a, long long b) {
    return a / std::gcd(a, b) * b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    vector<long long> primes = {
        1, 2, 3, 5, 7, 11, 13, 17, 19, 23, 29,
        31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73
    };

    while (T--) {
        int n;
        cin >> n;
        vector<long long> a(n), b(n), c(n);
        for (auto &x : a) cin >> x;
        for (auto &x : b) cin >> x;

        for (int i = 0; i < n; i++) {
            if (i == 0) {
                c[i] = gcd(a[0], a[1]);
            } else if (i == n - 1) {
                c[i] = gcd(a[n - 2], a[n - 1]);
            } else {
                long long L = gcd(a[i - 1], a[i]);
                long long R = gcd(a[i], a[i + 1]);
                c[i] = safe_lcm(L, R);
            }

            // If the minimum feasible changed value is already too large,
            // then the only usable base value is the original a[i].
            if (c[i] > b[i]) c[i] = a[i];
        }

        int P = (int)primes.size();
        vector<vector<long long>> dp(n, vector<long long>(P, NEG));

        auto value = [&](int i, int j) -> long long {
            return c[i] * primes[j];
        };

        auto changed = [&](int i, long long x) -> int {
            return (x != a[i]) ? 1 : 0;
        };

        // Base case
        dp[0][0] = (c[0] != a[0] ? 1 : 0);

        for (int j = 1; j < P; j++) {
            long long x = value(0, j);
            if (x <= b[0] && x != a[0] &&
                gcd(x, c[1]) == gcd(a[0], a[1])) {
                dp[0][j] = 1;
            }
        }

        // Transitions
        for (int i = 1; i < n; i++) {
            for (int k = 0; k < P; k++) {
                if (dp[i - 1][k] == NEG) continue;

                long long prev = value(i - 1, k);

                // j = 0 : use c[i]
                {
                    long long cur = c[i];
                    if (gcd(prev, cur) == gcd(a[i - 1], a[i])) {
                        dp[i][0] = max(dp[i][0], dp[i - 1][k] + changed(i, cur));
                    }
                }

                // j > 0 : use c[i] * prime
                for (int j = 1; j < P; j++) {
                    long long cur = value(i, j);
                    if (cur > b[i]) continue;
                    if (cur == a[i]) continue;
                    if (gcd(prev, cur) != gcd(a[i - 1], a[i])) continue;

                    // Look-ahead check against the minimum possible next value.
                    if (i + 1 < n) {
                        if (gcd(cur, c[i + 1]) != gcd(a[i], a[i + 1])) continue;
                    }

                    dp[i][j] = max(dp[i][j], dp[i - 1][k] + 1);
                }
            }
        }

        cout << max(0LL, *max_element(dp[n - 1].begin(), dp[n - 1].end())) << '\n';
    }

    return 0;
}