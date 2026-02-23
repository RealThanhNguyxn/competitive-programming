class Solution {
public:
    int minimumPrefixLength(vector<int>& nums) {
        const int n=nums.size();
        int len=1;
        for(int i=n-2; i>=0; i--){
            if (nums[i]<nums[i+1]) len++;
            else break;
        }
        return n-len;
    }
};
