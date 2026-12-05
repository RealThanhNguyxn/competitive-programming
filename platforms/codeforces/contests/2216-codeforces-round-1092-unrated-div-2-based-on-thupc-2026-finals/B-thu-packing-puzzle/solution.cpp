#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long t, h, u;
        cin >> t >> h >> u;

        long long ans;
        if (t > u + 2 * h) {
            ans = 2 * t + 3 * h + 2 * u + 1;
        } else {
            ans = 2 * t + 3 * h + 3 * u - min(t, u);
        }

        cout << ans << '\n';
    }
    return 0;
}