#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long n, m, d;
        cin >> n >> m >> d;

        long long hmax = d / m + 1;          // maximum boxes per tower
        long long ans = (n + hmax - 1) / hmax; // ceil(n / hmax)

        cout << ans << '\n';
    }
    return 0;
}