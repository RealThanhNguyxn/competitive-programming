#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAX_N = 1000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Binomial coefficients by Pascal's rule.
    vector<vector<int>> choose(MAX_N + 1, vector<int>(MAX_N + 1, 0));
    for (int n = 0; n <= MAX_N; ++n) {
        choose[n][0] = choose[n][n] = 1;
        for (int k = 1; k < n; ++k) {
            choose[n][k] = (choose[n - 1][k - 1] + choose[n - 1][k]) % MOD;
        }
    }

    // Powers of two.
    vector<int> pow2(2000005, 1);
    for (size_t i = 1; i < pow2.size(); ++i) pow2[i] = (pow2[i - 1] * 2LL) % MOD;

    // h[n]: digraphs on n labeled vertices where vertex 1 reaches all.
    vector<long long> h(MAX_N + 1, 0);
    h[1] = 1;
    for (int n = 2; n <= MAX_N; ++n) {
        long long value = pow2[n * (n - 1)];
        for (int k = 1; k < n; ++k) {
            long long term = (long long)choose[n - 1][k - 1] * h[k] % MOD;
            term = term * pow2[(n - k) * (n - 1)] % MOD;
            value = (value - term + MOD) % MOD;
        }
        h[n] = value;
    }

    // hm[m][k]: edges from a fixed m-set C plus internal edges on k
    // labeled vertices, such that every vertex is reachable from C
    // (edges back into C are forbidden).
    vector<vector<int>> hm(MAX_N + 1, vector<int>(MAX_N + 1, 0));
    for (int m = 1; m <= MAX_N; ++m) {
        hm[m][0] = 1;
        for (int k = 1; k + m <= MAX_N; ++k) {
            long long value = pow2[k * (k - 1) + m * k];
            for (int s = 0; s < k; ++s) {
                long long term = (long long)choose[k][s] * hm[m][s] % MOD;
                term = term * pow2[(k - s) * (k - 1)] % MOD;
                value = (value - term + MOD) % MOD;
            }
            hm[m][k] = (int)value;
        }
    }

    // a[n]: strongly connected digraphs, via the SCC of vertex 1.
    vector<long long> a(MAX_N + 1, 0);
    a[1] = 1;
    for (int n = 2; n <= MAX_N; ++n) {
        long long value = h[n];
        for (int m = 1; m < n; ++m) {
            long long term = (long long)choose[n - 1][m - 1] * a[m] % MOD;
            term = term * hm[m][n - m] % MOD;
            value = (value - term + MOD) % MOD;
        }
        a[n] = value;
    }

    int T;
    if (!(cin >> T)) return 0;
    while (T-- > 0) {
        int N;
        cin >> N;
        cout << a[N] << '\n';
    }
    return 0;
}
