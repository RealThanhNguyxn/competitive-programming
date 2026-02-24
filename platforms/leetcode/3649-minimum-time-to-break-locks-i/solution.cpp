class Solution {
public:
    int findMinimumTime(std::vector<int>& strength, int k, int x = 1) {

        int n = strength.size();
        std::unordered_map<int, int> memo;

        return minTime(strength, k, x, 0, memo, n); }

private:
    int minTime(std::vector<int>& strength, int k, int x, int mask, std::unordered_map<int, int>& memo, int n) {
        if (__builtin_popcount(mask) == n) return 0;

        if (memo.count(mask)) return memo[mask];

        int minTimeResult = std::numeric_limits<int>::max();

        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) continue;

            int currentTime = std::ceil(static_cast<double>(strength[i]) / x) +
                              minTime(strength, k, x + k, mask | (1 << i), memo, n);
            
            minTimeResult = std::min(minTimeResult, currentTime);  }

        memo[mask] = minTimeResult;
        return minTimeResult; }
};
