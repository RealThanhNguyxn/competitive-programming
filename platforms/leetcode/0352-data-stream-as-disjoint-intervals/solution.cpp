class SummaryRanges {
private:
    map<int,int> intervals;
    
public:
    SummaryRanges() {}
    
    void addNum(int val) {
        // If no intervals yet
        if (intervals.empty()) {
            intervals[val] = val;
            return;
        }
        
        // Find the first interval with start > val
        auto it = intervals.upper_bound(val);
        
        // Check left interval (previous)
        if (it != intervals.begin()) {
            auto prev = it; 
            prev--;
            if (prev->first <= val && val <= prev->second) {
                // Already covered
                return;
            }
        }
        
        int start = val;
        int end   = val;
        
        // Merge with left if adjacent
        if (it != intervals.begin()) {
            auto prev = it;
            prev--;
            if (prev->second + 1 == val) {
                start = prev->first;
                intervals.erase(prev);
            }
        }
        
        // Merge with right if adjacent
        if (it != intervals.end() && it->first == val + 1) {
            end = it->second;
            intervals.erase(it);
        }
        
        // Insert merged/new interval
        intervals[start] = end;
    }
    
    vector<vector<int>> getIntervals() {
        vector<vector<int>> res;
        for (auto &p : intervals) {
            res.push_back({p.first, p.second});
        }
        return res;
    }
};
