class Solution {
    public int countDistinct(int[] nums, int k, int p) {
        int ans=0;
        Set<String> set=new HashSet<>();
       for(int i=0;i<nums.length;i++){
        int count=0;
        String s="";
            for(int j=i;j<nums.length;j++){
                if(nums[j]%p==0){
                    count++;
                }
                if(count>k)break;
                s+=nums[j]+',';
                set.add(s);
            }
       } 
       return set.size();
    }
}
