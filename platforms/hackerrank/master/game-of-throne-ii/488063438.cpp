#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long base, long long exponent) {
    long long result = 1;
    while (exponent > 0) {
        if (exponent & 1) result = result * base % MOD;
        base = base * base % MOD;
        exponent >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;
    vector<int> counts(26, 0);
    for (size_t i = 0; i < s.size(); ++i) counts[s[i] - 'a']++;

    int odd_count = 0;
    int half_total = 0;
    vector<int> halves(26, 0);
    for (int i = 0; i < 26; ++i) {
        if (counts[i] % 2 == 1) ++odd_count;
        halves[i] = counts[i] / 2;
        half_total += halves[i];
    }
    if (odd_count > 1) {
        cout << 0 << '\n';
        return 0;
    }

    vector<long long> factorial(half_total + 1), inv_factorial(half_total + 1);
    factorial[0] = 1;
    for (int i = 1; i <= half_total; ++i) {
        factorial[i] = factorial[i - 1] * i % MOD;
    }
    inv_factorial[half_total] = mod_pow(factorial[half_total], MOD - 2);
    for (int i = half_total; i > 0; --i) {
        inv_factorial[i - 1] = inv_factorial[i] * i % MOD;
    }

    long long answer = factorial[half_total];
    for (int i = 0; i < 26; ++i) {
        answer = answer * inv_factorial[halves[i]] % MOD;
    }
    cout << answer << '\n';
    return 0;
}
