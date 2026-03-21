class Solution {
    int min=Integer.MAX_VALUE;
    boolean[][] dp;
    public int minimizeTheDifference(int[][] mat, int target) {
        int maxSum = 0;
        for (int i = 0; i < mat.length; i++) {
            int max = 0;
            for (int j = 0; j < mat[0].length; j++) {
                max = Math.max(max, mat[i][j]);
            }
            maxSum += max;
        }
        dp = new boolean[mat.length][maxSum];
        backtrack(mat,0,0,target);
        return min;
    }
    public void backtrack(int[][] mat,int r,int sum,int t)
    {
        if(r==mat.length)
        {
            int res = Math.abs(sum-t);
            min = Math.min(min,res);
            return;
        }
        if(dp[r][sum])
            return;
        dp[r][sum] = true;
        for(int c=0;c<mat[0].length;c++)
        {
            backtrack(mat,r+1,sum+mat[r][c],t);
        }
    }
}

