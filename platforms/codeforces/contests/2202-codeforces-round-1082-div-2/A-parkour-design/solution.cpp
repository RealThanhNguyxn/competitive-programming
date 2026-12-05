#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long x, y;
        cin >> x >> y;

        bool ok = true;
        if ((x + 4 * y) % 3 != 0) ok = false;
        if (x + 4 * y < 0) ok = false;
        if (x < 2 * y) ok = false;

        cout << (ok ? "YES" : "NO") << '\n';
    }

    return 0;
}