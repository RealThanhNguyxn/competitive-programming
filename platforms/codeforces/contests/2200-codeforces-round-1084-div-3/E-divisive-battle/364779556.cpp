#include <bits/stdc++.h>
using namespace std;

static const int MAXA = 1'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // SPF sieve
    vector<int> spf(MAXA + 1);
    for (int i = 0; i <= MAXA; i++) spf[i] = i;
    for (int i = 2; 1LL * i * i <= MAXA; i++) {
        if (spf[i] == i) {
            for (int j = i * i; j <= MAXA; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }

    auto primebase = [&](int x) -> int {
        if (x == 1) return 1;
        int last = -1;
        int distinct = 0;
        while (x > 1) {
            int p = spf[x];
            if (p != last) {
                distinct++;
                last = p;
                if (distinct >= 2) return -1;
            }
            while (x % p == 0) x /= p;
        }
        return last; // single prime factor
    };

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int &x : a) cin >> x;

        if (is_sorted(a.begin(), a.end())) {
            cout << "Bob\n";
            continue;
        }

        vector<int> b(n);
        int mn = INT_MAX;
        for (int i = 0; i < n; i++) {
            b[i] = primebase(a[i]);
            mn = min(mn, b[i]);
        }

        if (mn == -1) {
            cout << "Alice\n";
        } else if (is_sorted(b.begin(), b.end())) {
            cout << "Bob\n";
        } else {
            cout << "Alice\n";
        }
    }
    return 0;
}