class RangeFreqQuery {
private:
    unordered_map<int, vector<int>> pos;
public:
    RangeFreqQuery(vector<int>& arr) {
        for (int i = 0; i < arr.size(); ++i) {
            pos[arr[i]].push_back(i);
        }
    }
    
    int query(int left, int right, int value) {
        if (!pos.count(value)) return 0;
        
        auto &vec = pos[value];
        // Find first index >= left
        auto it1 = lower_bound(vec.begin(), vec.end(), left);
        // Find first index > right
        auto it2 = upper_bound(vec.begin(), vec.end(), right);
        
        return it2 - it1;
    }
};
