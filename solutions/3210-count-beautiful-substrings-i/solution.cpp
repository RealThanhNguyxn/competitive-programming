class Solution {
private:
    static inline bool isVowel(char ch) {
        return ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u';
    }
public:
    int beautifulSubstrings(string s, int k) {
        const int n = s.length();
        int p = 1;
        while (p * p % k) ++p;
        p *= 2;
        vector<vector<int>> mp(2 * n + 1);
        int res = 0, diff = n;
        mp[diff].push_back(-1);
        for (int i = 0, vowels = 0; i < n; ++i) {
            vowels += isVowel(s[i]) ? 1 : -1;
            int key = vowels + n;
            for (int x : mp[key]) {
                if ((i - x) % p == 0) ++res;
            }
            mp[key].push_back(i);
        }
        return res;
    }
};
