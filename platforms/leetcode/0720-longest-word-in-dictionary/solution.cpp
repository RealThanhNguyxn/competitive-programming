class Solution {
public:
    string longestWord(vector<string>& words) {
        unordered_set<string> st(words.begin(), words.end());
        string ans = "";
        
        for (auto &w : words) {
            // If w shorter than current best, skip
            if (w.size() < ans.size()) continue;
            
            bool ok = true;
            for (int i = 1; i < w.size(); i++) {
                if (!st.count(w.substr(0, i))) {
                    ok = false;
                    break;
                }
            }
            
            if (!ok) continue;
            
            // Update answer
            if (w.size() > ans.size() || (w.size() == ans.size() && w < ans)) {
                ans = w;
            }
        }
        
        return ans;
    }
};
