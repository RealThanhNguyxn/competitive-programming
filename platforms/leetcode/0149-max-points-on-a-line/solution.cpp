#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size();
        if (n <= 2) return n;

        int ans = 0;

        for (int i = 0; i < n; i++) {
            unordered_map<long long, int> mp;
            int same = 0;
            int best = 0;

            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];

                // Duplicate
                if (dx == 0 && dy == 0) {
                    same++;
                    continue;
                }

                // Vertical line
                if (dx == 0) {
                    dy = 1;
                }
                // Horizontal line
                else if (dy == 0) {
                    dx = 1;
                }
                else {
                    int g = gcd(dx, dy);
                    dx /= g;
                    dy /= g;

                    // Normalize sign: make dx positive
                    if (dx < 0) {
                        dx = -dx;
                        dy = -dy;
                    }
                }

                long long key = ((long long)dy << 32) | (unsigned int)dx;
                mp[key]++;
                best = max(best, mp[key]);
            }

            ans = max(ans, best + same + 1);
        }

        return ans;
    }
};
