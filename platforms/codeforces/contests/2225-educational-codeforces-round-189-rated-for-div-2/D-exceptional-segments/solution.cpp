#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
const int64 MOD = 998244353;

int64 count_rem(int64 L, int64 R, int rem) {
    if (L > R) return 0;

    auto up_to = [&](int64 n) -> int64 {
        if (n < rem) return 0;
        return (n - rem) / 4 + 1;
    };

    return up_to(R) - up_to(L - 1);
}

int64 count_zero(int64 L, int64 R) {
    int64 ans = count_rem(L, R, 3);
    if (L <= 0 && 0 <= R) ans++;
    return ans;
}

int64 count_one(int64 L, int64 R) {
    return count_rem(L, R, 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int64 n, x;
        cin >> n >> x;

        int64 z1 = count_zero(0, x - 1) % MOD;
        int64 z2 = count_zero(x, n) % MOD;
        int64 o1 = count_one(0, x - 1) % MOD;
        int64 o2 = count_one(x, n) % MOD;

        int64 ans = ((__int128)z1 * z2 + (__int128)o1 * o2) % MOD;
        cout << ans << '\n';
    }

    return 0;
}