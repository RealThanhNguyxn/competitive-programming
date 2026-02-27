class Solution {
public:
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> ans;
        vector<int> combo;
        backtrack(1, n, k, combo, ans);
        return ans;
    }

private:
    void backtrack(int start, int n, int k,
                   vector<int> &combo,
                   vector<vector<int>> &ans) {
        // If combination is complete
        if (combo.size() == k) {
            ans.push_back(combo);
            return;
        }

        // Prune if remaining numbers are too few
        for (int i = start; i <= n - (k - combo.size()) + 1; i++) {
            combo.push_back(i);          // choose i
            backtrack(i + 1, n, k, combo, ans);
            combo.pop_back();            // backtrack
        }
    }
};
