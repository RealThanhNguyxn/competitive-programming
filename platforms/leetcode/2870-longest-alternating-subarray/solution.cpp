class Solution {
public:
    int alternatingSubarray(vector<int>& nums) {
        int ans = -1, n = nums.size() , k = 2;
        bool flag = true;
        for(int i = 0; i<n-1; i++){
            if((flag == true && nums[i]+1 == nums[i+1]) || (flag == false && nums[i+1]+1 == nums[i])){
                ans = max(ans , k);
                if(i+2 < n && nums[i] == nums[i+2]){
                    k++;
                    ans = max(ans , k);
                    flag = !flag;
                }else{
                    k = 2;
                    flag = true;
                }
            }
        }
        return ans;
    }
};
