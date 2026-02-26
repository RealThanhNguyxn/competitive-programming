class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        int n = s.size();
        string t = (s + s).substr(1, 2*n - 2);
        return t.find(s) != string::npos;
    }
};
