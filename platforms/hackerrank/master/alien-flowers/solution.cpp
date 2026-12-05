#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const int MAX_N = 400005;

long long mod_pow(long long base, long long exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<long long> factorial(MAX_N), inv_factorial(MAX_N);
    factorial[0] = 1;
    for (int i = 1; i < MAX_N; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[MAX_N - 1] = mod_pow(factorial[MAX_N - 1], MOD - 2);
    for (int i = MAX_N - 1; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    auto choose = [&](long long n, long long k) -> long long {
        if (k < 0 || k > n || n < 0) return 0;
        return factorial[n] * inv_factorial[k] % MOD * inv_factorial[n - k] % MOD;
    };

    long long A, B, C, D;
    if (!(cin >> A >> B >> C >> D)) return 0;

    // Ways to split the red flowers into r runs (A = reds - r) and the
    // blue flowers into b runs (C = blues - b).
    auto run_ways = [&](long long same_pairs, long long runs) -> long long {
        if (runs == 0) return same_pairs == 0 ? 1 : 0;
        return choose(same_pairs + runs - 1, runs - 1);
    };

    long long answer = 0;
    if (B == D) {
        // Start and end with R (r = B + 1, b = B), or start and end with B.
        answer = (answer + run_ways(A, B + 1) * run_ways(C, B)) % MOD;
        answer = (answer + run_ways(A, B) * run_ways(C, B + 1)) % MOD;
    } else if (B == D + 1) {
        // Start with R, end with B: r = b = B.
        answer = run_ways(A, B) * run_ways(C, B) % MOD;
    } else if (D == B + 1) {
        // Start with B, end with R: r = b = D.
        answer = run_ways(A, D) * run_ways(C, D) % MOD;
    }
    cout << answer << '\n';
    return 0;
}
