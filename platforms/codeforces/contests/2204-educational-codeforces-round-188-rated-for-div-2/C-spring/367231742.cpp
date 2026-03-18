#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

long long gcdll(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

// returns lcm(a,b), but if it exceeds limit, returns limit+1
long long lcm_cap(long long a, long long b, long long limit) {
    long long g = gcdll(a, b);
    i128 val = (i128)(a / g) * b;
    if (val > limit) return limit + 1;
    return (long long)val;
}

long long cnt(long long m, long long x) {
    if (x > m) return 0;
    return m / x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long a, b, c, m;
        cin >> a >> b >> c >> m;

        long long ab = lcm_cap(a, b, m);
        long long ac = lcm_cap(a, c, m);
        long long bc = lcm_cap(b, c, m);
        long long abc = lcm_cap(ab, c, m);

        long long A = 6 * cnt(m, a) - 3 * cnt(m, ab) - 3 * cnt(m, ac) + 2 * cnt(m, abc);
        long long B = 6 * cnt(m, b) - 3 * cnt(m, ab) - 3 * cnt(m, bc) + 2 * cnt(m, abc);
        long long C = 6 * cnt(m, c) - 3 * cnt(m, ac) - 3 * cnt(m, bc) + 2 * cnt(m, abc);

        cout << A << ' ' << B << ' ' << C << '\n';
    }
    return 0;
}