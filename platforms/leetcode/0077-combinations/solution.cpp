class Solution {
public:
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> res;
        if (k == 0) return {{}};
        if (k > n) return res;

        vector<int> idx(k);
        for (int i = 0; i < k; ++i) idx[i] = i + 1;

        while (true) {
            res.push_back(idx);

            int i = k - 1;
            // idx[i] max = n - (k-1-i) = n - k + i + 1
            while (i >= 0 && idx[i] == n - k + i + 1) --i;
            if (i < 0) break;

            ++idx[i];
            for (int j = i + 1; j < k; ++j) idx[j] = idx[j - 1] + 1;
        }
        return res;
    }
};

