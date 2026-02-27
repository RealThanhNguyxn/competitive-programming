class Solution {
public:
    int numberOfSubstrings(string s) {
        int n = s.size(), ans = 0;
        // freq array for 'a', 'b', 'c'
        vector<int> count(3, 0);

        int left = 0;  // left pointer of sliding window
        for (int right = 0; right < n; ++right) {
            // include s[right] in window
            count[s[right] - 'a']++;

            // shrink window from left while it still contains all 3
            while (count[0] > 0 && count[1] > 0 && count[2] > 0) {
                // if valid, move left to reduce window
                count[s[left] - 'a']--;
                left++;
            }

            // all substrings ending at right that include all 3
            ans += left;
        }
        return ans;
    }
};
