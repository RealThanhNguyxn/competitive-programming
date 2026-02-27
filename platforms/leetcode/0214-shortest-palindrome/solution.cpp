class Solution {
public:
    string shortestPalindrome(string s) {
        string rev = s;
        reverse(rev.begin(), rev.end());
        
        string t = s + "#" + rev;

        // Build LPS (longest prefix suffix) array
        vector<int> lps(t.size(), 0);
        for (int i = 1, j = 0; i < t.size(); i++) {
            while (j > 0 && t[i] != t[j]) {
                j = lps[j - 1];
            }
            if (t[i] == t[j]) {
                j++;
            }
            lps[i] = j;
        }

        int longestPalPref = lps.back();
        string suffix = s.substr(longestPalPref);
        reverse(suffix.begin(), suffix.end());

        return suffix + s;
    }
};
