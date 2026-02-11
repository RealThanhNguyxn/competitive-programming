class Solution {
    public long maxTaxiEarnings(int n, int[][] rides) {
        Arrays.sort(rides, (a, b)->a[0]-b[0]);
        long[] dp=new long[rides.length];
        Arrays.fill(dp, -1);
        return helper(0, rides, dp);

    }

    public long helper(int i, int[][] rides, long[] dp){
        if(i>=rides.length) return 0;
        if(dp[i]!=-1) return dp[i];
        long ans = 0;
        ans=Math.max(ans, helper(i+1, rides, dp));
        int[] ride=rides[i];
        long cost = ride[1]-ride[0]+ride[2];
        int binIndex=binary(rides, ride[1])+1;
        ans=Math.max(ans, cost + helper(binIndex, rides, dp));
        return dp[i]=ans;
    }

    public int binary(int[][] rides, int target){
        int low=0;
        int high=rides.length-1;
        int ans = rides.length;
        while(low<=high){
            int mid = (low+high)/2;
            if(rides[mid][0]<target){
                ans=mid;
                low = mid+1;
            }else high = mid-1;
        }
        return ans;
    }
}
