class Solution {//Tc=o(n+m) Sc=o(m) DP array removed from space
    public int deleteAndEarn(int[] nums) {
        int max=0;
        for(int num:nums)max=Math.max(max,num);
        int[] points=new int[max+1];
        for(int num:nums)points[num]+=num;
        int prev2=0; int prev1=points[1];
        for(int i=2;i<=max;i++){
            int curr=Math.max(prev1,prev2+points[i]);
            prev2=prev1;
            prev1=curr;
        }
        return prev1;
    }
}

//Standard dp Tc=o(n+m)  SC=o(m) with dp array
        // int max=0;
        // for(int num:nums)max=Math.max(max,num);
        // int[] points=new int[max+1];
        // for(int num:nums)points[num]+=num;
        // int[] dp=new int[max+1];
        // dp[0]=0; dp[1]=points[1];
        // for(int i=2;i<=max;i++){
        //    dp[i]=Math.max(dp[i-1],dp[i-2]+points[i]);
        // }
        // return dp[max];
