#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long c;
        string s;
        cin >> n >> c >> s;

        // If w1=0 or wn=0 => f=0 => always divisible by c => answer -1
        if (s[0] == '0' || s[n - 1] == '0') {
            cout << -1 << '\n';
            continue;
        }

        long long ans_mod = 1;
        long long rem = c;

        // i runs from 1..n-1, s is 0-indexed => s[i-1]
        for (int i = 1; i <= n - 1; i++) {
            long long factor;
            if (s[i - 1] == '1') factor = 2;
            else factor = (long long)(i - 1);

            ans_mod = (ans_mod * (factor % MOD)) % MOD;

            long long g = std::gcd(factor, rem);
            rem /= g;
        }

        if (rem == 1) cout << -1 << '\n';
        else cout << ans_mod << '\n';
    }
    return 0;
}