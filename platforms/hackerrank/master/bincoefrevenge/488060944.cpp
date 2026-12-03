#include <bits/stdc++.h>
using namespace std;

using u128 = unsigned __int128;

string to_string_u128(u128 value) {
    if (value == 0) return "0";
    string digits;
    while (value > 0) {
        int digit = (int)(value % 10);
        digits.push_back(char('0' + digit));
        value /= 10;
    }
    reverse(digits.begin(), digits.end());
    return digits;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_count;
    if (!(cin >> test_count)) return 0;
    while (test_count--) {
        unsigned long long n, p;
        cin >> n >> p;

        // Digits of n in base p, least significant first.
        vector<unsigned long long> digits;
        unsigned long long rest = n;
        while (rest > 0) {
            digits.push_back(rest % p);
            rest /= p;
        }
        if (digits.empty()) digits.push_back(0);
        int digit_count = (int)digits.size();

        // Kummer's theorem: v_p(C(n, k)) equals the number of borrows
        // when subtracting k from n in base p. Digit DP over k with
        // borrow state b and borrow count v. Partial counts stay below
        // p^digit_count < p * n <= 10^36, so unsigned __int128 is safe.
        vector<u128> dp0(digit_count + 2, 0), dp1(digit_count + 2, 0);
        vector<u128> next0(digit_count + 2, 0), next1(digit_count + 2, 0);
        dp0[0] = 1;
        for (unsigned long long digit : digits) {
            fill(next0.begin(), next0.end(), (u128)0);
            fill(next1.begin(), next1.end(), (u128)0);
            for (int borrow = 0; borrow <= 1; ++borrow) {
                const vector<u128> &dp = (borrow == 0 ? dp0 : dp1);
                // Choices of k's digit with no borrow out / with borrow out.
                unsigned long long no_borrow = (digit >= (unsigned long long)borrow)
                    ? (digit - (unsigned long long)borrow + 1ULL) : 0ULL;
                unsigned long long with_borrow = p - digit + (unsigned long long)borrow - 1ULL;
                for (int v = 0; v <= digit_count; ++v) {
                    if (dp[v] == 0) continue;
                    if (no_borrow > 0) next0[v] += dp[v] * (u128)no_borrow;
                    if (with_borrow > 0) next1[v + 1] += dp[v] * (u128)with_borrow;
                }
            }
            dp0.swap(next0);
            dp1.swap(next1);
        }

        int max_v = digit_count + 1;
        while (max_v > 0 && dp0[max_v] == 0) --max_v;
        for (int v = 0; v <= max_v; ++v) {
            if (v > 0) cout << ' ';
            cout << to_string_u128(dp0[v]);
        }
        cout << '\n';
    }
    return 0;
}
