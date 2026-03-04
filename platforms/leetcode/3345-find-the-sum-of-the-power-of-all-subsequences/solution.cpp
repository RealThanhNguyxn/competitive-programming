class Solution {
public:
int dp[101][101] = {}, mod = 1000000007;
int modPow(int x, unsigned int y, unsigned int m)
{
    if (y == 0)
        return 1;
    long p = modPow(x, y / 2, m) % m;
    p = (p * p) % m;
    return y % 2 ? (p * x) % m : p;
}
long long dfs(int i, int k, vector<int> &nums) {
    if (k == 0)
        return modPow(2, nums.size() - i, mod);
    if (k < 0 || i >= nums.size())
        return 0;
    if (dp[i][k] == 0)
        dp[i][k] = (1LL + 2 * dfs(i + 1, k, nums) + dfs(i + 1, k - nums[i], nums)) % mod;
    return dp[i][k] - 1;
}
int sumOfPower(vector<int>& nums, int k) {
    return dfs(0, k, nums);
}
};
