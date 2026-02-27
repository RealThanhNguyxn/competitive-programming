class RangeModule {
private:
    // store disjoint intervals [start, end)
    vector<pair<int,int>> intervals;

public:
    RangeModule() {}

    void addRange(int left, int right) {
        vector<pair<int,int>> merged;
        int n = intervals.size();
        int newLeft = left, newRight = right;
        bool inserted = false;

        for (int i = 0; i < n; ++i) {
            // current interval
            auto &cur = intervals[i];

            // no overlap & current interval is completely before
            if (cur.second < newLeft) {
                merged.push_back(cur);
            }
            // no overlap & current interval is completely after
            else if (cur.first > newRight) {
                // insert new interval before placing this one if not yet
                if (!inserted) {
                    merged.push_back({newLeft, newRight});
                    inserted = true;
                }
                merged.push_back(cur);
            }
            // overlapping intervals -> merge
            else {
                newLeft = min(newLeft, cur.first);
                newRight = max(newRight, cur.second);
            }
        }

        // if new interval hasn't been added yet
        if (!inserted) 
            merged.push_back({newLeft, newRight});

        intervals.swap(merged);
    }

    bool queryRange(int left, int right) {
        // binary search for the interval with start ≤ left
        int lo = 0, hi = intervals.size() - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (intervals[mid].second < left) {
                lo = mid + 1;
            } else if (intervals[mid].first > left) {
                hi = mid - 1;
            } else {
                // found interval that might cover the query
                return intervals[mid].first <= left && intervals[mid].second >= right;
            }
        }
        return false;
    }

    void removeRange(int left, int right) {
        vector<pair<int,int>> result;
        for (auto &cur : intervals) {
            if (cur.second <= left || cur.first >= right) {
                // no overlap
                result.push_back(cur);
            } else {
                // partial overlap may split interval
                if (cur.first < left)
                    result.push_back({cur.first, left});
                if (cur.second > right)
                    result.push_back({right, cur.second});
            }
        }
        intervals.swap(result);
    }
};
