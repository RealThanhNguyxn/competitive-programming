#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int64 isqrtInt(int64 x) {
    int64 r = (int64)sqrt((long double)x);
    while ((r + 1) * (r + 1) <= x) r++;
    while (r * r > x) r--;
    return r;
}

int64 countOnCircle(int64 d) {
    int64 total = 0;
    int64 lim = isqrtInt(d);
    for (int64 x = 0; x <= lim; x++) {
        int64 rem = d - x * x;
        int64 y = isqrtInt(rem);
        if (y * y != rem) continue;
        if (x == 0 && y == 0) total += 1;
        else if (x == 0 || y == 0) total += 2;
        else total += 4;
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int64 d, k;
        cin >> d >> k;
        cout << (countOnCircle(d) <= k ? "possible" : "impossible") << "\n";
    }
    return 0;
}
