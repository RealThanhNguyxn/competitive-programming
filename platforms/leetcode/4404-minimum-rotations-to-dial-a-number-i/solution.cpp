
class Solution {
public:
    int minRotations(string s) {
        int ans = 0;
        int cur = 0;

        for (char c : s) {
            int d = c - '0';
            int diff = abs(d - cur);

            ans += min(diff, 10 - diff);
            cur = d;
        }

        return ans;
    }
};

