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

        ll ones = 0;
        ll sumBig = 0;
        ll cap = 0;
        int bigCnt = 0;

        for (int i = 0; i < n; i++) {
            ll x;
            cin >> x;

            if (x == 1) {
                ones++;
            } else {
                bigCnt++;
                sumBig += x;
                cap += (x - 2) / 2;
            }
        }

        if (bigCnt == 0) {
            cout << 0 << '\n';
            continue;
        }

        ll capacity = cap;
        if (bigCnt == 1) capacity++;

        ll ans = sumBig + min(ones, capacity);

        if (ans < 3) ans = 0;

        cout << ans << '\n';
    }

    return 0;
}