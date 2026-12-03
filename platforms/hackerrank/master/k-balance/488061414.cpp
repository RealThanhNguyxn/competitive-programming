#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
const long long INV2 = 500000004LL;

long long mod_norm(long long x) {
    x %= MOD;
    if (x < 0) x += MOD;
    return x;
}

long long sum_arithmetic(unsigned long long first, unsigned long long last) {
    if (first > last) return 0;
    unsigned long long count = last - first + 1;
    long long value = (long long)(first % (unsigned long long)MOD) + (long long)(last % (unsigned long long)MOD);
    value = value % MOD * (long long)(count % (unsigned long long)MOD) % MOD;
    return value * INV2 % MOD;
}

// Sum of d-digit balanced numbers (d > k) not exceeding bound.
// The balance condition reduces to: sum of first a digits equals
// sum of last a digits, where a = min(k, d - k); middle digits are free.
long long digit_dp(int d, const string &bound, int k) {
    int a = min(k, d - k);
    int max_diff = 9 * a;
    int size = 2 * max_diff + 1;
    int offset = max_diff;
    vector<vector<long long>> count(2, vector<long long>(size, 0));
    vector<vector<long long>> sum(2, vector<long long>(size, 0));
    vector<vector<long long>> next_count(2, vector<long long>(size, 0));
    vector<vector<long long>> next_sum(2, vector<long long>(size, 0));
    count[1][offset] = 1;
    for (int pos = 0; pos < d; ++pos) {
        for (int tight = 0; tight < 2; ++tight) {
            fill(next_count[tight].begin(), next_count[tight].end(), 0);
            fill(next_sum[tight].begin(), next_sum[tight].end(), 0);
        }
        int coeff = (pos < a) ? 1 : (pos >= d - a ? -1 : 0);
        int low = (pos == 0) ? 1 : 0;
        for (int tight = 0; tight < 2; ++tight) {
            int high = tight ? (bound[pos] - '0') : 9;
            for (int diff = -max_diff; diff <= max_diff; ++diff) {
                long long ways = count[tight][diff + offset];
                if (ways == 0) continue;
                long long ways_sum = sum[tight][diff + offset];
                for (int digit = low; digit <= high; ++digit) {
                    int next_tight = (tight && digit == high) ? 1 : 0;
                    int next_diff = diff + coeff * digit;
                    next_count[next_tight][next_diff + offset] =
                        (next_count[next_tight][next_diff + offset] + ways) % MOD;
                    next_sum[next_tight][next_diff + offset] =
                        (next_sum[next_tight][next_diff + offset] + ways_sum * 10 + ways * digit) % MOD;
                }
            }
        }
        count.swap(next_count);
        sum.swap(next_sum);
    }
    return (sum[0][offset] + sum[1][offset]) % MOD;
}

long long prefix_sum(unsigned long long x, int k) {
    if (x == 0) return 0;
    string digits = to_string(x);
    int max_len = (int)digits.size();
    long long total = 0;
    unsigned long long first = 1;
    for (int d = 1; d <= max_len; ++d) {
        if (d <= k) {
            if (d < max_len) {
                total = (total + sum_arithmetic(first, first * 10 - 1)) % MOD;
            } else {
                total = (total + sum_arithmetic(first, x)) % MOD;
            }
        } else {
            string bound = (d < max_len) ? string(d, '9') : digits;
            total = (total + digit_dp(d, bound, k)) % MOD;
        }
        first *= 10ULL;
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unsigned long long left, right;
    int k;
    if (!(cin >> left >> right >> k)) return 0;
    long long answer = mod_norm(prefix_sum(right, k) - prefix_sum(left - 1, k));
    cout << answer << '\n';
    return 0;
}
