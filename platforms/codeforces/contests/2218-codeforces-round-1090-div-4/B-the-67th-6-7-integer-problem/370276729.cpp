#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long sum = 0, mx = LLONG_MIN;
        for (int i = 0; i < 7; i++) {
            long long x;
            cin >> x;
            sum += x;
            mx = max(mx, x);
        }
        cout << 2 * mx - sum << '\n';
    }
    return 0;
}