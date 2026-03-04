#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        // Nếu mảng rỗng thì không cần xử lý
        if (intervals.empty()) return {};

        // Sắp xếp các intervals theo điểm bắt đầu (start time)
        sort(intervals.begin(), intervals.end());

        vector<vector<int>> merged;
        
        for (const auto& interval : intervals) {
            // Nếu merged rỗng hoặc không có overlap
            if (merged.empty() || merged.back()[1] < interval[0]) {
                merged.push_back(interval);
            } 
            // Nếu có overlap, gộp lại bằng cách cập nhật điểm kết thúc (end time)
            else {
                merged.back()[1] = max(merged.back()[1], interval[1]);
            }
        }

        return merged;
    }
};
