#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    while (q--) {
        string a, b;
        cin >> a >> b;

        int n = (int)a.size();
        int m = (int)b.size();

        vector<char> dp(m + 1, 0), ndp(m + 1, 0);
        dp[0] = 1;

        for (int i = 0; i < n; i++) {
            char ca = a[i];
            fill(ndp.begin(), ndp.end(), 0);

            // match empty b: only possible if we delete all lowercase so far
            ndp[0] = dp[0] && islower((unsigned char)ca);

            for (int j = 1; j <= m; j++) {
                // option 1: delete ca if it's lowercase
                if (islower((unsigned char)ca) && dp[j]) ndp[j] = 1;

                // option 2: use ca (maybe uppercase it) to match b[j-1]
                if (toupper((unsigned char)ca) == b[j - 1] && dp[j - 1]) ndp[j] = 1;
            }

            dp.swap(ndp);
        }

        cout << (dp[m] ? "YES\n" : "NO\n");
    }

    return 0;
}
