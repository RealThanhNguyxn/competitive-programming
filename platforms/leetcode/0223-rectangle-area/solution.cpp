#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int computeArea(int x1, int y1, int x2, int y2,
                    int x3, int y3, int x4, int y4) {

        // Individual rectangle areas
        long long area1 = (long long)(x2 - x1) * (y2 - y1);
        long long area2 = (long long)(x4 - x3) * (y4 - y3);

        // Overlap width
        long long overlapW = max(0, min(x2, x4) - max(x1, x3));
        // Overlap height
        long long overlapH = max(0, min(y2, y4) - max(y1, y3));

        long long overlapArea = overlapW * overlapH;

        return (int)(area1 + area2 - overlapArea);
    }
};
