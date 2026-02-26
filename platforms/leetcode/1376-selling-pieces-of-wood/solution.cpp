class Solution {
public:
long long sellingWood(int m, int n, vector<vector<int>>& prices) {
	vector<vector<int>> p(m + 1, vector<int>(n + 1, 0));
	vector<vector<long long>> memo(m + 1, vector<long long>(n + 1, -1));
	for (auto &pri: prices) p[pri[0]][pri[1]] = pri[2];
	return dp(m, n, memo, p);
}
long long dp(int i, int j, vector<vector<long long>> &memo, vector<vector<int>> &p) {
	if (i == 0 || j == 0) return 0;
	if (memo[i][j] > -1) return memo[i][j];
	long long ans = p[i][j];
	for (int ii = 1; ii <= i / 2; ii++) 
		ans = max(ans, dp(ii, j, memo, p) + dp(i - ii, j, memo, p));
	for (int jj = 1; jj <= j / 2; jj++) 
		ans = max(ans, dp(i, jj, memo, p) + dp(i, j - jj, memo, p));
	return memo[i][j] = ans;
}
};
