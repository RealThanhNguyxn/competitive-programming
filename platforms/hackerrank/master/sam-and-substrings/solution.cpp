#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long MOD = 1000000007LL;

    string s;
    cin >> s;

    long long dp = 0;
    long long ans = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        long long d = s[i] - '0';
        long long pos = i + 1; // 1-indexed
        dp = (dp * 10 + d * pos) % MOD;
        ans = (ans + dp) % MOD;
    }

    cout << ans << "\n";
    return 0;
}
