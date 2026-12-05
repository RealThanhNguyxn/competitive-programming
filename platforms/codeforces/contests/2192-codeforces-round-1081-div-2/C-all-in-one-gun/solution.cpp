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
        int64 h, k;
        cin >> n >> h >> k;

        vector<int64> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];

        int64 S = 0;
        for (int i = 1; i <= n; ++i) S += a[i];

        int64 full = h / S;
        int64 rem = h % S;

        if (rem == 0) {
            // Kill exactly at the end of the last full magazine
            cout << full * n + (full - 1) * k << '\n';
            continue;
        }

        // Prefix sums, prefix minimums, suffix maximums
        vector<int64> pref(n + 1, 0), prefMin(n + 1, 0), sufMax(n + 2, 0);
        prefMin[0] = (int64)4e18;
        for (int i = 1; i <= n; ++i) {
            pref[i] = pref[i - 1] + a[i];
            prefMin[i] = min(prefMin[i - 1], a[i]);
        }

        sufMax[n + 1] = -(int64)4e18; // no suffix
        for (int i = n; i >= 1; --i) {
            sufMax[i] = max(sufMax[i + 1], a[i]);
        }

        int bestI = n; // always possible with i=n (no swap needed)
        for (int i = 1; i <= n; ++i) {
            int64 gain = 0;
            if (i < n) {
                gain = max<int64>(0, sufMax[i + 1] - prefMin[i]);
            }
            int64 bestPrefix = pref[i] + gain;
            if (bestPrefix >= rem) {
                bestI = i;
                break;
            }
        }

        int64 ans = full * (n + k) + bestI;
        cout << ans << '\n';
    }

    return 0;
}