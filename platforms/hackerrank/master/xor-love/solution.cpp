#include <array>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int BIT_COUNT = 20;
    const long long MOD = 1000000007LL;

    int n;
    if (!(cin >> n)) {
        return 0;
    }
    vector<int> values(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> values[i];
    }

    // prefix[i][b] counts numbers among values[1..i] with bit b set.
    vector<array<int, 20>> prefix(n + 1);
    prefix[0].fill(0);
    for (int i = 1; i <= n; ++i) {
        prefix[i] = prefix[i - 1];
        for (int bit = 0; bit < BIT_COUNT; ++bit) {
            if ((values[i] >> bit) & 1) {
                ++prefix[i][bit];
            }
        }
    }

    int query_count;
    cin >> query_count;
    while (query_count--) {
        long long k;
        int left;
        int right;
        cin >> k >> left >> right;

        long long length = right - left + 1;
        long long answer = 0;
        for (int bit = 0; bit < BIT_COUNT; ++bit) {
            long long ones = prefix[right][bit] - prefix[left - 1][bit];
            long long zeros = length - ones;
            long long pairs;
            if ((k >> bit) & 1LL) {
                // Bit is 1 exactly for pairs whose own bits agree.
                pairs = zeros * (zeros - 1) / 2 + ones * (ones - 1) / 2;
            } else {
                // Bit is 1 exactly for pairs whose own bits differ.
                pairs = zeros * ones;
            }
            answer = (answer + (pairs % MOD) * (1LL << bit)) % MOD;
        }
        cout << answer << '\n';
    }
    return 0;
}
