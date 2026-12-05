#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<long long> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        vector<long long> b = a;
        sort(b.begin(), b.end());

        long long med = b[n / 2];

        const int NEG = -1e9;
        vector<int> dp(n + 1, NEG);
        dp[0] = 0;

        for (int i = 0; i < n; i++) {
            if (dp[i] < 0) continue;

            int less = 0, greater = 0;

            for (int j = i; j < n; j++) {
                if (a[j] < med) less++;
                else if (a[j] > med) greater++;

                int len = j - i + 1;

                if (len % 2 == 1) {
                    int half = len / 2;

                    if (less <= half && greater <= half) {
                        dp[j + 1] = max(dp[j + 1], dp[i] + 1);
                    }
                }
            }
        }

        cout << dp[n] << '\n';
    }

    return 0;
}