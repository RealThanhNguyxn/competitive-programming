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
        vector<long long> a(n), pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            pref[i + 1] = pref[i] + a[i];
        }

        long long S = pref[n];
        bool ok = false;

        vector<char> exact(n + 1, 0);
        exact[0] = exact[n] = 1;

        for (int i = 1; i < n; ++i) {
            long long lhs = pref[i] * 1LL * n;
            long long rhs = S * 1LL * i;

            if (lhs < rhs) {
                ok = true;   // some point is below the global chord
                break;
            }
            if (lhs == rhs) exact[i] = 1;
        }

        if (ok) {
            cout << "Yes\n";
            continue;
        }

        bool bad = false;
        for (int i = 0; i < n; ++i) {
            if (!exact[i] && !exact[i + 1]) {
                bad = true;
                break;
            }
        }

        cout << (bad ? "No\n" : "Yes\n");
    }
    return 0;
}