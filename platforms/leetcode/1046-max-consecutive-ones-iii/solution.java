class Solution {
    public int longestOnes(int[] nums, int k) {
        int left = 0 ;
        int right = 0 ;
        int maxlength = 0;
        int length = 0;
        int zeros = 0;

        while(right<nums.length){
            if(nums[right] == 0){
                zeros++;
            }
            while(zeros>k){
                if(nums[left]==0){
                zeros--;
                left=left+1;
                }
                else{
                    left++;
                }

            }
            length=right-left+1;
            maxlength= Math.max(maxlength,length);
            right++;
        }
        return maxlength;
    }
}
