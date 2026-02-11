class Solution {
public:
    int characterReplacement(string s, int k) {
        int l = 0, r = 0, n = s.size(), ans = 1, max_freq = 1;
        vector<int> v(26, 0);
    
        while (r < n) {
            int window_size = r-l+1;
            v[s[r] - 'A']++;
            max_freq = max(max_freq, v[s[r] - 'A']);

            if (window_size - max_freq > k) {
                v[s[l] - 'A']--;
                l++;
            }

            ans = max(r-l+1, ans);
            r++;
        }

        return ans;
    }
};
