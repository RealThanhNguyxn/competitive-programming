class Solution {
public:
    vector<int> occurrencesOfElement(vector<int>& nums, vector<int>& queries, int x) {
        vector<int> occur{};
        for(int n = 0; n < nums.size(); ++n)
            if(nums[n] == x)
                occur.push_back(n);
        int sz = queries.size();
        vector<int> ans(sz, -1);
        for(int i = 0; i < sz; ++i)
            if(queries[i] <= occur.size())
                ans[i] = occur[queries[i]-1];
        
        return ans;
    }
};
