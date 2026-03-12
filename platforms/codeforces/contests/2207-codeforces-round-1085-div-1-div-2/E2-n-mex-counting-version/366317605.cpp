#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> a(n);
        for (auto &x : a) cin >> x;

        bool ok = true;
        for (int i = 0; i < n; i++) {
            if (a[i] < n - i - 1 || a[i] > n) ok = false;
            if (i > 0 && a[i] > a[i - 1]) ok = false;
        }

        if (!ok) {
            cout << 0 << '\n';
            continue;
        }

        long long ans = 1;
        for (int i = 0; i < n; i++) {
            if (i > 0 && a[i] == a[i - 1]) {
                ans = ans * (a[i] - (n - i - 1)) % MOD;
            } else {
                ans = ans * (i + 1) % MOD;
            }
        }

        cout << ans << '\n';
    }
    return 0;
}