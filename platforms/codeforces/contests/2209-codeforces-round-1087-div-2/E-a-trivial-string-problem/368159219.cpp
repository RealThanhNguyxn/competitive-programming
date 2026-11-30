#include <bits/stdc++.h>
using namespace std;

static long long solve_query(const string& s, int l, int r) {
    // work on s[l..r], 0-indexed inclusive
    int m = r - l + 1;
    vector<int> pi(m, 0), sb(m, 0), dp(m, 0);

    // prefix function on substring s[l..r]
    for (int i = 1; i < m; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[l + i] != s[l + j]) j = pi[j - 1];
        if (s[l + i] == s[l + j]) ++j;
        pi[i] = j;

        if (j == 0) {
            sb[i] = 0;
        } else if (pi[j - 1] == 0) {
            sb[i] = j;
        } else {
            sb[i] = sb[j - 1];
        }
    }

    long long ans = 0;
    for (int i = 0; i < m; ++i) {
        if (sb[i] == 0) dp[i] = 1;
        else dp[i] = dp[i - sb[i]] + 1;
        ans += dp[i];
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        string s;
        cin >> s;

        while (q--) {
            int l, r;
            cin >> l >> r;
            --l; --r;
            cout << solve_query(s, l, r) << '\n';
        }
    }
    return 0;
}