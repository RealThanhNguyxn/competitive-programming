class Solution {
    public int[] minOperations(int[] nums) {
        int[] ans = new int [nums.length];
        for(int i=0; i<nums.length; i++){
            int k=0;
            while(true){
                if(isPalindrome(nums[i]-k)) { 
                    ans[i]=k;
                    break;
                }
                else if (isPalindrome(nums[i]+k)){
                    ans[i]=k;
                    break;
                }
                k++;
            }
        }
        return ans;
    }
    boolean isPalindrome(int n){
        String str = Integer.toBinaryString(n);
        int start=0, end=str.length()-1;
        while(start<end){
            if(str.charAt(start)!=str.charAt(end)) return false;
            start++;
            end--;
        }
        return true;
    }
}
