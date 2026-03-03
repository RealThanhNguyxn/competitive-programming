class Solution {
private:
    int dp[51];
    
    int find(int ind, string& s, unordered_set<string>& st) {
        if (ind == s.size()) return 0;

        if (dp[ind] != -1) return dp[ind];

        int skip = 1 + find(ind + 1, s, st);
        int take = INT_MAX;
        
        for (int i = ind; i < s.size(); i++) {
            if (st.count(s.substr(ind, i - ind + 1))) {
                take = min(take, find(i + 1, s, st));
            }
        }
        
        return dp[ind] = min(take, skip);
    }
    
public:
    int minExtraChar(string s, vector<string>& dictionary) {
        unordered_set<string> st(dictionary.begin(), dictionary.end());
        memset(dp, -1, sizeof(dp));
        return find(0, s, st);
    }
};
