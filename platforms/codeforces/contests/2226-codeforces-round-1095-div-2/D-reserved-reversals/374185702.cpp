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

        vector<int> a(n);
        vector<int> odd, even;

        for (int i = 0; i < n; i++) {
            cin >> a[i];
            if (a[i] & 1) odd.push_back(a[i]);
            else even.push_back(a[i]);
        }

        const int INF = 1e9;

        int odd_min = INF, odd_max = -INF;
        int even_min = INF, even_max = -INF;

        for (int x : odd) {
            odd_min = min(odd_min, x);
            odd_max = max(odd_max, x);
        }

        for (int x : even) {
            even_min = min(even_min, x);
            even_max = max(even_max, x);
        }

        bool ok = true;

        // Check inversions among even values.
        if (even.size() >= 2) {
            int pref_max = even[0];

            for (int i = 1; i < (int)even.size(); i++) {
                int x = even[i];

                if (pref_max > x) {
                    // Need an odd z with z < x or z > pref_max.
                    if (odd_min > x && odd_max < pref_max) {
                        ok = false;
                        break;
                    }
                } else {
                    pref_max = x;
                }
            }
        }

        // Check inversions among odd values.
        if (ok && odd.size() >= 2) {
            int pref_max = odd[0];

            for (int i = 1; i < (int)odd.size(); i++) {
                int x = odd[i];

                if (pref_max > x) {
                    // Need an even z with z < x or z > pref_max.
                    if (even_min > x && even_max < pref_max) {
                        ok = false;
                        break;
                    }
                } else {
                    pref_max = x;
                }
            }
        }

        cout << (ok ? "YES\n" : "NO\n");
    }

    return 0;
}