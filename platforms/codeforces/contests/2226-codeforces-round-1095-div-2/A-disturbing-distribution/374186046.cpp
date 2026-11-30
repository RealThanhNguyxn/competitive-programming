#include <bits/stdc++.h>
using namespace std;

const long long MOD = 676767677;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        long long ans = 0;

        for (int x : a) {
            if (x > 1) {
                ans = (ans + x) % MOD;
            }
        }

        if (a.back() == 1) {
            ans = (ans + 1) % MOD;
        }

        cout << ans << '\n';
    }

    return 0;
}