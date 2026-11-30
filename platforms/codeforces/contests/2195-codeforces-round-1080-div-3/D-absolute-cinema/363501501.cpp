#include <bits/stdc++.h>
using namespace std;

static inline long long div_exact(long long num, long long den) {
    // Guaranteed divisible by statement (unique solution)
    return num / den;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> f(n + 1);
        for (int i = 1; i <= n; i++) cin >> f[i];

        vector<long long> a(n + 1, 0);

        if (n == 2) {
            a[1] = f[2];
            a[2] = f[1];
            cout << a[1] << " " << a[2] << "\n";
            continue;
        }

        // a[2..n-1] from second differences
        for (int i = 2; i <= n - 1; i++) {
            long long s2 = f[i + 1] - 2LL * f[i] + f[i - 1]; // = 2*a[i]
            a[i] = div_exact(s2, 2);
        }

        // Compute a1 using f(n)
        __int128 sum_mid_fn = 0;
        for (int i = 2; i <= n - 1; i++) {
            sum_mid_fn += (__int128)a[i] * (n - i);
        }
        long long rhs1 = (long long)((__int128)f[n] - sum_mid_fn);
        a[1] = div_exact(rhs1, n - 1);

        // Compute an using f(1)
        __int128 sum_mid_f1 = 0;
        for (int i = 2; i <= n - 1; i++) {
            sum_mid_f1 += (__int128)a[i] * (i - 1);
        }
        long long rhsn = (long long)((__int128)f[1] - sum_mid_f1);
        a[n] = div_exact(rhsn, n - 1);

        for (int i = 1; i <= n; i++) {
            cout << a[i] << (i == n ? '\n' : ' ');
        }
    }
    return 0;
}
