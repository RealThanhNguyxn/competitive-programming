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

int solve(vector<int> a) {
    long long even_count = 0;
    long long odd_count = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i] % 2 == 0) ++even_count;
        else ++odd_count;
    }
    long long ways = mod_pow(2, even_count);
    if (odd_count > 0) ways = ways * mod_pow(2, odd_count - 1) % MOD;
    ways = (ways - 1 + MOD) % MOD;  // exclude the empty subset
    return (int)ways;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    cout << solve(a) << '\n';
    return 0;
}
