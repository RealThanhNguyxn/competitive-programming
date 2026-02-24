class Solution{
    public:
    int minSwap(vector<int>& nums1, vector<int>& nums2){
        int prev[2] = {0, 1};
        
        for(int i=1;i<nums1.size();i++){
            int curr[2] = {INT_MAX, INT_MAX};

            if(nums1[i] > nums1[i-1] && nums2[i] > nums2[i-1]){
                curr[1] = prev[1]+1;
                curr[0] = prev[0];
            }

            if(nums1[i] > nums2[i-1] && nums2[i] > nums1[i-1]){
                curr[1] = min(curr[1], prev[0]+1);
                curr[0] = min(curr[0], prev[1]);
            }
            prev[0] = curr[0];
            prev[1] = curr[1];
        }
        return min(prev[0], prev[1]);
    }
};
