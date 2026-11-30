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
        vector<int> p(n + 1), inv(n + 1);
        for (int i = 1; i <= n; ++i) {
            cin >> p[i];
            inv[p[i]] = i;
        }

        vector<int> diff(n + 3, 0);

        for (int i = 1; i <= n; ++i) {
            int L = i + 1;
            int R = (p[i] <= i ? n + 1 : p[i]);
            diff[L]++;
            diff[R + 1]--;
        }

        int ans = 0, cur = 0;
        for (int t = 1; t <= n + 1; ++t) {
            cur += diff[t];

            if (t == n + 1) {
                ans = max(ans, cur);
            } else if (t >= 2 && inv[t] < t) {
                ans = max(ans, cur);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}