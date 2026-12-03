#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<long long> coins(n);
    for (int i = 0; i < n; ++i) cin >> coins[i];
    sort(coins.begin(), coins.end());
    coins.erase(unique(coins.begin(), coins.end()), coins.end());

    // Drop coin values whose multiples are already covered by a smaller coin.
    vector<long long> minimal;
    for (size_t i = 0; i < coins.size(); ++i) {
        bool redundant = false;
        for (size_t j = 0; j < coins.size(); ++j) {
            if (i != j && coins[i] % coins[j] == 0) redundant = true;
        }
        if (!redundant) minimal.push_back(coins[i]);
    }
    coins.swap(minimal);
    int m = (int)coins.size();

    const long long limit = (long long)1000000000000000000LL;
    vector<pair<long long, int>> subsets;  // (lcm, sign)
    for (int mask = 1; mask < (1 << m); ++mask) {
        __int128 lcm = 1;
        int bits = 0;
        for (int i = 0; i < m; ++i) {
            if (mask & (1 << i)) {
                ++bits;
                long long g = std::__gcd((long long)lcm, coins[i]);
                lcm = lcm / g * coins[i];
                if (lcm > limit) break;
            }
        }
        if (lcm <= limit) {
            int sign = (bits % 2 == 1) ? 1 : -1;
            subsets.push_back(make_pair((long long)lcm, sign));
        }
    }

    auto count_up_to = [&](long long x) -> long long {
        if (x <= 0) return 0;
        __int128 total = 0;
        for (size_t i = 0; i < subsets.size(); ++i) {
            total += (__int128)subsets[i].second * (x / subsets[i].first);
        }
        return (long long)total;
    };

    int d;
    cin >> d;
    while (d--) {
        long long L, R;
        cin >> L >> R;
        cout << count_up_to(R) - count_up_to(L - 1) << '\n';
    }
    return 0;
}
