class Solution {
public:
    vector<int> decode(vector<int>& encoded, int first) {
        vector<int> ans(1,first);
        for(auto a:encoded ){
            ans.push_back(ans.back()^a);
        }
        return ans;
    }
};
