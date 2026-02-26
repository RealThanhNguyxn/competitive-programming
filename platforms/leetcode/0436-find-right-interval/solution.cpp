class Solution {
public:
    vector<int> findRightInterval(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<pair<int,int>> starts;
        starts.reserve(n);
        
        // Store (start, index)
        for (int i = 0; i < n; i++) {
            starts.emplace_back(intervals[i][0], i);
        }
        
        // Sort by start value
        sort(starts.begin(), starts.end());
        
        vector<int> ans(n, -1);
        for (int i = 0; i < n; i++) {
            int endVal = intervals[i][1];
            
            // Find leftmost start >= endVal
            int l = 0, r = n - 1;
            int pos = n;
            while (l <= r) {
                int mid = l + (r - l) / 2;
                if (starts[mid].first >= endVal) {
                    pos = mid;
                    r = mid - 1;
                } else {
                    l = mid + 1;
                }
            }
            
            if (pos < n) {
                ans[i] = starts[pos].second;
            }
        }
        
        return ans;
    }
};
