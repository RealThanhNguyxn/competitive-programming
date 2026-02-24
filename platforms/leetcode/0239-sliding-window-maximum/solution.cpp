class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        multiset<int, greater<int>> s;
        int n = nums.size();
        vector<int> v;
        for(int i=0; i<k; i++) {
            s.insert(nums[i]);
        }
        v.push_back(*s.begin());
        for(int i=k; i<n; i++) {
            s.erase(s.find(nums[i-k]));
            s.insert(nums[i]);
            v.push_back(*s.begin());
        }
        return v;
    }
};
