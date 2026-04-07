#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    vector<int> ns(t);
    int mx = 0;
    for (int i = 0; i < t; i++) {
        cin >> ns[i];
        mx = max(mx, ns[i]);
    }

    int need = mx - 1;
    vector<long long> primes;
    for (long long x = 2; (int)primes.size() < need; x++) {
        bool ok = true;
        for (long long p : primes) {
            if (p * p > x) break;
            if (x % p == 0) {
                ok = false;
                break;
            }
        }
        if (ok) primes.push_back(x);
    }

    for (int n : ns) {
        vector<long long> a(n);

        a[0] = primes[0];
        for (int i = 1; i <= n - 2; i++) {
            a[i] = primes[i - 1] * primes[i];
        }
        a[n - 1] = primes[n - 2];

        for (int i = 0; i < n; i++) {
            if (i) cout << ' ';
            cout << a[i];
        }
        cout << '\n';
    }

    return 0;
}