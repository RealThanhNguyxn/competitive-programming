class Solution {
public:
    int numSpecial(vector<vector<int>>& mat) {
        const int m = (int)mat.size();
        const int n = (int)mat[0].size();

        vector<int> colSum(n, 0);
        vector<int> oneCol(m, -1);

        for (int i = 0; i < m; ++i) {
            int cnt = 0, idx = -1;
            const auto& row = mat[i];
            for (int j = 0; j < n; ++j) {
                if (row[j] == 1) {
                    ++cnt;
                    idx = j;
                    ++colSum[j];
                }
            }
            if (cnt == 1) oneCol[i] = idx;
        }

        int ans = 0;
        for (int i = 0; i < m; ++i) {
            int j = oneCol[i];
            if (j != -1 && colSum[j] == 1) ++ans;
        }
        return ans;
    }
};
