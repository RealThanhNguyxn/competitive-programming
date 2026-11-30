#include <bits/stdc++.h>
using namespace std;

static long long digit_sum(long long y) {
    long long s = 0;
    while (y > 0) {
        s += y % 10;
        y /= 10;
    }
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long x;
        cin >> x;

        int ans = 0;
        for (long long y = x; y <= x + 90; y++) {
            if (y - digit_sum(y) == x) ans++;
        }
        cout << ans << "\n";
    }
    return 0;
}