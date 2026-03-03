class Solution {
public:
    vector<int> lastVisitedIntegers(vector<int>& nums) {
        int n = nums.size() , k = 0;
        vector<int> seen, ans;

        for(auto x : nums){
            if(x >= 0){
                seen.push_back(x);
                k = 0;
            }else{
                k++;
                if(k>seen.size()){
                    ans.push_back(-1);
                }else{
                    ans.push_back(seen[seen.size() - k]);
                }
            }
        }
        return ans;
    }
};
