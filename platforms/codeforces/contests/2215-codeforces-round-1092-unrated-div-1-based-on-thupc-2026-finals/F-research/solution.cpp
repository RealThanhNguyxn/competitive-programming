#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

static int64 K;
static unordered_map<int64, int64> memo;

int64 solve_top(int64 n) {
    // Official small-state base used in the editorial code
    if (n < 3 * K) return n - K + 1;

    auto it = memo.find(n);
    if (it != memo.end()) return it->second;

    int64 mod = n % (2 * K);
    if (mod == K) return memo[n] = 1;

    int64 x = (n + K) / (2 * K);
    int64 res;

    if (mod == K + 1) {
        res = 1 + min(solve_top(n - x), solve_top(n - x + 1));
    } else if ((n - x) % (2 * K) == K - 1) {
        res = 1 + min(solve_top(n - x), solve_top(n - x - 1));
    } else {
        // Jump over multiple consecutive identical transitions
        int64 t = (n + K) - 2 * K * x;   // same as (n + K) % (2K)
        if (t >= x) {
            int64 b = t / x;
            res = solve_top(n - b * x) + b;
        } else {
            res = solve_top(n - x) + 1;
        }
    }

    return memo[n] = res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int64 n, k, s;
        cin >> n >> k >> s;

        K = k;
        memo.clear();

        if (n <= k) {
            cout << 1 << '\n';
            continue;
        }

        // Bob sees the green card first
        if ((s - 1) % (2 * k) >= k) {
            cout << 0 << '\n';
            continue;
        }

        int64 x = (s - 1) / (2 * k);

        if (x == 0) {
            cout << solve_top(n) << '\n';
        } else {
            int64 a = solve_top(n - x - 1);
            int64 b = solve_top(n - x);
            int64 c = solve_top(n - x + 1);

            if (b > a && b > c) cout << max(a, c) << '\n';
            else cout << b << '\n';
        }
    }
    return 0;
}