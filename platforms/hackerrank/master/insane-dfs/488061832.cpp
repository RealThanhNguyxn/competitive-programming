#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long a, long long e) {
    long long result = 1;
    while (e > 0) {
        if (e & 1) result = result * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n, -1);
    for (int i = 0; i < n; ++i) {
        string token;
        cin >> token;
        if (token != "?") a[i] = stoi(token);
    }
    if (n == 0) {
        cout << 0 << '\n';
        return 0;
    }
    if (a[0] != -1 && a[0] != 0) {
        cout << 0 << '\n';
        return 0;
    }
    a[0] = 0;

    int max_n = 2 * n + 1000;
    vector<long long> factorial(max_n + 1), inv_factorial(max_n + 1);
    factorial[0] = 1;
    for (int i = 1; i <= max_n; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[max_n] = mod_pow(factorial[max_n], MOD - 2);
    for (int i = max_n; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    auto C = [&](long long N, long long K) -> long long {
        if (K < 0 || K > N || N < 0) return 0;
        return factorial[(size_t)N] * inv_factorial[(size_t)K] % MOD *
               inv_factorial[(size_t)(N - K)] % MOD;
    };

    // Walks of L steps from depth x to depth d, steps up at most 1, depth >= 1.
    auto ways_to = [&](long long L, long long x, long long d) -> long long {
        if (L == 0) return (x == d) ? 1 : 0;
        if (d < 1 || x < 1) return 0;
        long long top = 2 * L + x - d - 1;
        long long ans = C(top, L - 1) - C(top, L - d - 1);
        return (ans % MOD + MOD) % MOD;
    };

    // Walks of L steps from depth x to any depth.
    auto ways_any = [&](long long L, long long x) -> long long {
        if (x < 1) return 0;
        long long top = 2 * L + x - 1;
        long long ans = C(top, L) - C(top, L + x + 1);
        return (ans % MOD + MOD) % MOD;
    };

    long long answer = 1;
    int prev_pos = 0;
    int prev_depth = 0;
    for (int i = 1; i < n; ++i) {
        if (a[i] == -1) continue;
        if (a[i] == 0) {
            answer = 0;
            break;
        }
        long long L = i - prev_pos;
        long long factor;
        if (prev_depth == 0) {
            factor = (L == 1) ? (a[i] == 1 ? 1 : 0) : ways_to(L - 1, 1, a[i]);
        } else {
            factor = ways_to(L, prev_depth, a[i]);
        }
        answer = answer * factor % MOD;
        if (answer == 0) break;
        prev_pos = i;
        prev_depth = a[i];
    }

    if (answer != 0) {
        long long L = (n - 1) - prev_pos;
        if (L > 0) {
            long long factor = (prev_depth == 0) ? ways_any(L - 1, 1)
                                                 : ways_any(L, prev_depth);
            answer = answer * factor % MOD;
        }
    }

    cout << answer % MOD << '\n';
    return 0;
}
