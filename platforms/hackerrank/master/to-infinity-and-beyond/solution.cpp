#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    vector<array<long long, 3>> queries(t);
    long long max_min = 0;
    for (int i = 0; i < t; ++i) {
        cin >> queries[i][0] >> queries[i][1] >> queries[i][2];
        max_min = max(max_min, min(queries[i][0], queries[i][1]));
    }

    vector<long long> inv(max_min + 2);
    inv[1] = 1;
    for (long long i = 2; i <= max_min + 1; ++i) {
        inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
    }

    for (int i = 0; i < t; ++i) {
        long long x = queries[i][0];
        long long y = queries[i][1];
        long long z = queries[i][2];
        long long m = min(x, y);
        long long x_mod = x % MOD;
        long long y_mod = y % MOD;
        long long z1_mod = (z - 1) % MOD;

        // Answer = sum_{u=0}^{m-1} C(x, u+1) C(y, u+1) * P(u),
        // where P(u) = sum_{r=0}^{u} C(z-1, r).
        long long cx = 1;       // C(x, u)
        long long cy = 1;       // C(y, u)
        long long cz = 1;       // C(z-1, u)
        long long prefix = 1;   // P(u)
        long long answer = 0;
        for (long long u = 0; u < m; ++u) {
            cx = cx * ((x_mod - u + MOD) % MOD) % MOD * inv[u + 1] % MOD;
            cy = cy * ((y_mod - u + MOD) % MOD) % MOD * inv[u + 1] % MOD;
            answer = (answer + cx * cy % MOD * prefix) % MOD;
            cz = cz * ((z1_mod - u + MOD) % MOD) % MOD * inv[u + 1] % MOD;
            prefix = (prefix + cz) % MOD;
        }
        cout << answer << '\n';
    }
    return 0;
}
