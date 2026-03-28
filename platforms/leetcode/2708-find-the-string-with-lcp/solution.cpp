class Solution {
public:
    string findTheString(vector<vector<int>>& lcp) {
        const int n = (int)lcp.size();
        string s(n, 0);

        // 1) Greedy construction
        char c = 'a';
        for (int i = 0; i < n; ++i) {
            if (s[i]) continue;
            if (c > 'z') return "";

            int* row = lcp[i].data();
            for (int j = i; j < n; ++j) {
                if (row[j] > 0) s[j] = c;
            }
            ++c;
        }

        // 2) Validate using only half the matrix, but check symmetry on the fly
        for (int i = n - 1; i >= 0; --i) {
            int* row = lcp[i].data();

            // diagonal must be full suffix length
            if (row[i] != n - i) return "";

            int* nextRow = (i + 1 < n) ? lcp[i + 1].data() : nullptr;
            char ci = s[i];

            for (int j = n - 1; j > i; --j) {
                int expected = 0;
                if (ci == s[j]) {
                    expected = 1;
                    if (j + 1 < n) expected += nextRow[j + 1];
                }

                if (row[j] != expected || lcp[j][i] != expected) return "";
            }
        }

        return s;
    }
};
