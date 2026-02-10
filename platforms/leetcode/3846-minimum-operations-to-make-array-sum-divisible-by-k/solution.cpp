class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        int count=0,sum=0;
        for(int n:nums){
            sum+=n;
        }
        int max=*max_element(nums.begin(),nums.end());
        while(sum%k!=0){
            sum-=1;
            count++;
        }
        return count;
    }
};
