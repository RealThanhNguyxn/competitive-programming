#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        int64 h;
        cin >> n >> h;
        vector<int64> a(n), cnt(n);

        for (auto &x : a) cin >> x;

        // cnt[i] = water drained by one drain in column i
        for (int i = 0; i < n; i++) {
            int64 mx = a[i];
            cnt[i] = h - mx;

            for (int j = i + 1; j < n; j++) {
                mx = max(mx, a[j]);
                cnt[i] += h - mx;
            }

            mx = a[i];
            for (int j = i - 1; j >= 0; j--) {
                mx = max(mx, a[j]);
                cnt[i] += h - mx;
            }
        }

        int64 ans = 0;

        // Try all pairs of drain columns i <= j
        for (int i = 0; i < n; i++) {
            int arg = i;
            int64 mx = a[i];
            for (int j = i; j < n; j++) {
                if (a[j] > mx) {
                    mx = a[j];
                    arg = j;
                }
                ans = max(ans, cnt[i] + cnt[j] - cnt[arg]);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}