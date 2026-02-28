class Solution { //Tc=o(n) Sc=o(1)  optimized Version of space
    public int fib(int n) {
        if(n<=1)return n;
        int prev2=0;
        int prev1=1;
        for(int i=2;i<=n;i++){
            int curr=prev1+prev2;
            prev2=prev1;
            prev1=curr;
        }
        return prev1;
    }
}


//standard DP version  Tc=o(n) Sc=o(n)
        // if(n<=1)return n;
        // int[] dp=new int[n+1];
        // dp[0]=0;
        // dp[1]=1;
        // for(int i=2;i<=n;i++){
        //     dp[i]=dp[i-1]+dp[i-2];
        // }
        // return dp[n];

//Native approach Tc=o(2^n)
        // if(n<=1)return n;
        // return fib(n-1)+fib(n-2);
