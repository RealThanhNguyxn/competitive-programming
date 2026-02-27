class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_set<int> window;
        
        for (int i = 0; i < nums.size(); i++) {
            if (window.find(nums[i]) != window.end()) {
                return true; // found duplicate within k range
            }
            window.insert(nums[i]);

            // Keep window size <= k
            if (window.size() > k) {
                window.erase(nums[i - k]);
            }
        }
        return false;
    }
};
