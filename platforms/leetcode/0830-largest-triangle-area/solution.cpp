#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    double largestTriangleArea(vector<vector<int>>& points) {
        double maxArea = 0.0;
        int n = points.size();
        
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    // Vector from i to j
                    double x1 = points[j][0] - points[i][0];
                    double y1 = points[j][1] - points[i][1];
                    // Vector from i to k
                    double x2 = points[k][0] - points[i][0];
                    double y2 = points[k][1] - points[i][1];
                    
                    // Cross product area formula
                    double area = fabs(x1 * y2 - x2 * y1) / 2.0;
                    maxArea = max(maxArea, area);
                }
            }
        }
        
        return maxArea;
    }
};
