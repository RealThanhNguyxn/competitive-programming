#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<ll> a(n);
        ll M = 0;

        for (int i = 0; i < n; i++) {
            cin >> a[i];
            M = max(M, a[i]);
        }

        sort(a.begin(), a.end());

        ll mex = 0;
        for (ll x : a) {
            if (x == mex) {
                mex++;
            } else if (x > mex) {
                break;
            }
        }

        ll ans = 1LL * n * (M + mex)
               - mex * (mex - 1) / 2
               - min(M, mex);

        cout << ans << '\n';
    }

    return 0;
}