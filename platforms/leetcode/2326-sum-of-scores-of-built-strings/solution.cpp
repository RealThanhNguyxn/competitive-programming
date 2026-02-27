class Solution {
public:
    long long sumScores(string s) {
        int n = s.size();
        vector<int> z(n, 0);

        int l = 0, r = 0;
        for (int i = 1; i < n; i++) {
            // If we're inside a previous Z segment, use its value as a starting point
            if (i <= r) {
                z[i] = min(r - i + 1, z[i - l]);
            }
            // Extend match with prefix
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
                z[i]++;
            }
            // Update the Z-box
            if (i + z[i] - 1 > r) {
                l = i;
                r = i + z[i] - 1;
            }
        }

        long long ans = n;           // score for s itself
        for (int x : z) ans += x;    // scores of all other suffixes
        return ans;
    }
};
