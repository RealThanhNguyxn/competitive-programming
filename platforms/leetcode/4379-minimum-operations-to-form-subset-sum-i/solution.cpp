class Solution {
    public:
    int minOperations(vector<int>& nums, int sum) {
    const int INF = 1e9;
    vector<int> dp(sum + 1, INF);
    dp[0] = 0;
    for (int x : nums) {
    vector<pair<int, int>> options;
    options.reserve(24);
    options.emplace_back(x, 0);
    for (int value = x / 2, cost = 1; value >= 1; value /= 2, ++cost) {
    options.emplace_back(value, cost);
    }
    for (int value = x * 2, cost = 1; value <= sum; value *= 2, ++cost) {
    options.emplace_back(value, cost);
    }
    for (int total = sum; total >= 0; --total) {
    for (const auto& [value, cost] : options) {
    if (value <= total && dp[total - value] != INF) {
    dp[total] = min(dp[total], dp[total - value] + cost);
    }
    }
    }
    }
    return dp[sum] == INF ? -1 : dp[sum];
    }
    };
