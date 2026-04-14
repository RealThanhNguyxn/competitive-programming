#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long p, q;
        cin >> p >> q;

        long long s = p + 2 * q;
        long long N = 2 * s + 1;

        bool found = false;

        for (long long d = 1; d * d <= N; ++d) {
            if (N % d != 0) continue;

            long long a = d;
            long long b = N / d;

            // Since N is odd, both divisors are odd automatically.
            long long n = (a - 1) / 2;
            long long m = (b - 1) / 2;

            if (n >= 1 && m >= 1 && llabs(n - m) <= p) {
                cout << n << ' ' << m << '\n';
                found = true;
                break;
            }
        }

        if (!found) cout << -1 << '\n';
    }

    return 0;
}