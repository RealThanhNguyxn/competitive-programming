#include <iostream>

using namespace std;

const long long MOD = 1000000007LL;

// An element rational + radical * sqrt(2) of the ring Z[sqrt(2)].
struct RingValue {
    long long rational;
    long long radical;
};

RingValue multiply(const RingValue& left, const RingValue& right) {
    RingValue result;
    result.rational = (left.rational * right.rational % MOD +
                       2 * (left.radical * right.radical % MOD)) % MOD;
    result.radical = (left.rational * right.radical % MOD +
                      left.radical * right.rational % MOD) % MOD;
    return result;
}

// F(n) is the rational part of (3 + 2 sqrt(2))^n, because the
// conjugate power contributes the same rational part and
// F(n) = (r^n + r^-n) / 2 for r = 3 + 2 sqrt(2).
long long sequence_value(long long n) {
    RingValue result = {1, 0};
    RingValue base = {3, 2};
    while (n > 0) {
        if (n & 1LL) {
            result = multiply(result, base);
        }
        base = multiply(base, base);
        n >>= 1LL;
    }
    return result.rational;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }
    // Summing F(|sum(S) - sum(complement)|) over all subsets
    // factors as the product over i of (r^a_i + r^-a_i) = 2 F(a_i).
    long long answer = 1;
    for (int i = 0; i < n; ++i) {
        long long value;
        cin >> value;
        answer = answer * (2 * sequence_value(value) % MOD) % MOD;
    }
    cout << answer << '\n';
    return 0;
}
