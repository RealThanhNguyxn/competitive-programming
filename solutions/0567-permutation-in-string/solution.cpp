class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        int n = s1.size();
        int m = s2.size();
        if (n > m) return false;
        vector<int> king(26, 0), queen(26, 0);
        for (char c : s1) {
            king[c - 'a']++;
        }
        for (int i = 0; i < m; i++) {
            queen[s2[i] - 'a']++;
            if (i >= n) {
                queen[s2[i - n] - 'a']--;
            }
            if (king == queen) {
                return true;
            }
        }
        return false;
    }
};
