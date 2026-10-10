
class Solution {
public:
    int minRotations(int n, string s) {
        auto dist = [](int a, int b) {
            int diff = abs(a - b);
            return min(diff, 10 - diff);
        };

        int base = 0;
        int cur = 0;

        for (char c : s) {
            int d = c - '0';
            base += dist(cur, d);
            cur = d;
        }

        int best = 0;
        int last = s[n - 1] - '0';

        for (int k = 0; k < n; k++) {
            int prev = (k == 0) ? 0 : s[k - 1] - '0';
            int original = dist(prev, s[k] - '0');
            int changed = dist(prev, last);

            best = min(best, changed - original);
        }

        return base + best;
    }
};

