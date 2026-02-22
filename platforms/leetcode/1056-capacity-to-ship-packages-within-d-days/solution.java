class Solution {
    public int shipWithinDays(int[] weights, int days) {
        int ans =0, start =Integer.MIN_VALUE, end = 0;
        for (int i :weights){
            end+=i;
            if(i>start) start=i;
        }
        while(start<=end){
            int mid = start + (end-start)/2;
            if(isPossible(weights,days,mid)){
                ans = mid;
                end = mid-1;
            }
            else{
                start=mid+1;
            }
        }
        return  ans;    
    }
    public boolean isPossible(int[] weights, int days , int mid){
        int tDay=1;
        int sum=0;
        for(int i : weights){
            if(sum+i<=mid) sum+=i;
            else {
               tDay++;
               sum=i; 
            }
        }
        return (tDay<= days);
    }
}
