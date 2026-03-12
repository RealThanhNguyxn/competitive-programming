class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        const int OFFSET = 20000; // safely covers diff range
        unordered_set<long long> bad; // states already proven false

        function<bool(int, int, int)> dfs = [&](int i, int j, int diff) -> bool {
            if (i == (int)s1.size() && j == (int)s2.size()) {
                return diff == 0;
            }

            long long key = ((long long)i << 22) | ((long long)j << 16) | (diff + OFFSET);
            if (bad.count(key)) return false;

            // Parse number(s) from s1 => s1 contributes more unmatched chars
            if (i < (int)s1.size() && isdigit(s1[i])) {
                int val = 0;
                for (int k = i; k < (int)s1.size() && k < i + 3 && isdigit(s1[k]); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (dfs(k + 1, j, diff + val)) return true;
                }
            }

            // Parse number(s) from s2 => s2 contributes more unmatched chars
            if (j < (int)s2.size() && isdigit(s2[j])) {
                int val = 0;
                for (int k = j; k < (int)s2.size() && k < j + 3 && isdigit(s2[k]); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (dfs(i, k + 1, diff - val)) return true;
                }
            }

            // diff > 0 means s1 is ahead by diff original chars,
            // so consume one letter from s2 if possible
            if (diff > 0) {
                if (j < (int)s2.size() && isalpha(s2[j])) {
                    if (dfs(i, j + 1, diff - 1)) return true;
                }
            }
            // diff < 0 means s2 is ahead, so consume one letter from s1
            else if (diff < 0) {
                if (i < (int)s1.size() && isalpha(s1[i])) {
                    if (dfs(i + 1, j, diff + 1)) return true;
                }
            }
            // diff == 0 => next letters must match exactly
            else {
                if (i < (int)s1.size() && j < (int)s2.size() &&
                    isalpha(s1[i]) && isalpha(s2[j]) && s1[i] == s2[j]) {
                    if (dfs(i + 1, j + 1, 0)) return true;
                }
            }

            bad.insert(key);
            return false;
        };

        return dfs(0, 0, 0);
    }
};
