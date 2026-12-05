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

int solve(int n, int m) {
    static vector<long long> factorial;
    static vector<long long> inv_factorial;
    static bool built = false;
    if (!built) {
        const int max_n = 200;
        factorial.assign(max_n + 1, 1);
        inv_factorial.assign(max_n + 1, 1);
        for (int i = 1; i <= max_n; ++i) {
            factorial[i] = factorial[i - 1] * i % MOD;
        }
        inv_factorial[max_n] = mod_pow(factorial[max_n], MOD - 2);
        for (int i = max_n; i > 0; --i) {
            inv_factorial[i - 1] = inv_factorial[i] * i % MOD;
        }
        built = true;
    }
    long long answer = factorial[n + m] * inv_factorial[n] % MOD;
    answer = answer * inv_factorial[m] % MOD;
    return (int)answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n, m;
        cin >> n >> m;
        cout << solve(n, m) << '\n';
    }
    return 0;
}
