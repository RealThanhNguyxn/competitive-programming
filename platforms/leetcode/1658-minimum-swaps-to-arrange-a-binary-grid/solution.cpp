class Solution {
public:
    int minSwaps(std::vector<std::vector<int>>& grid) {
        int n = (int)grid.size();

        // n <= 200 => trailing zeros fits in uint8_t
        uint8_t zeros[200];

        for (int i = 0; i < n; ++i) {
            int z = 0;
            for (int j = n - 1; j >= 0 && grid[i][j] == 0; --j) ++z;
            zeros[i] = (uint8_t)z;
        }

        int ans = 0;
        for (int i = 0; i < n; ++i) {
            int need = n - 1 - i;
            int j = i;
            while (j < n && zeros[j] < need) ++j;
            if (j == n) return -1;

            ans += j - i;

            uint8_t val = zeros[j];
            for (int k = j; k > i; --k) zeros[k] = zeros[k - 1];
            zeros[i] = val;
        }
        return ans;
    }
};
