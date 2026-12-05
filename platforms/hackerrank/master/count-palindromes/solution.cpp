#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

int64 triangular(int64 x) {
    return (int64)((i128)x * (x + 1) / 2);
}

// Largest x with x(x+1)/2 <= k.
int64 largest_triangular_root(int64 k) {
    int64 x = (int64)((sqrt((long double)(8.0L * k + 1.0L)) - 1.0L) / 2.0L);
    while (triangular(x + 1) <= k) ++x;
    while (triangular(x) > k) --x;
    return x;
}

int solve(long k) {
    int64 remaining = k;
    int64 answer = 0;

    // First block of a's: gain T(x1).
    int64 x1 = largest_triangular_root(remaining);
    answer += x1;
    remaining -= triangular(x1);
    if (remaining == 0) return (int)answer;

    // Second block (b followed by a's): gain T(x2 + 1).
    int64 y = largest_triangular_root(remaining);
    answer += y;
    remaining -= triangular(y);
    if (remaining == 0) return (int)answer;
    if (remaining == 1) return (int)(answer + 1);  // append c

    // Later blocks (b followed by a's): gain T(x + 2) - 1.
    while (true) {
        int64 z = largest_triangular_root(remaining + 1);
        int64 x = z - 2;
        answer += 1 + x;
        remaining -= triangular(z) - 1;
        if (remaining == 0) return (int)answer;
        if (remaining == 1) return (int)(answer + 1);  // append c
        if (x == 0) return (int)(answer + 1);          // append b
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T-- > 0) {
        long k;
        cin >> k;
        cout << solve(k) << '\n';
    }
    return 0;
}
