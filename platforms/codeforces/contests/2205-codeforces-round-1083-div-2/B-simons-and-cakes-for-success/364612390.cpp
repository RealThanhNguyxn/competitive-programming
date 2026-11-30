#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;

        long long k = 1;
        for (long long p = 2; p * p <= n; ++p) {
            if (n % p == 0) {
                k *= p;
                while (n % p == 0) n /= p;
            }
        }
        if (n > 1) k *= n; // remaining prime factor
        cout << k << "\n";
    }
    return 0;
}