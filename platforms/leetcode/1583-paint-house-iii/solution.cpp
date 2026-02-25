class Solution {
public:
    int n,m;
    int dp[100][21][101];

    int func(int idx, int pcolor, int tar, vector<int>& h, vector<vector<int>>& c)
    {
        if(idx==m) 
        {
            if(tar==0) return 0;
            return 1e8;
        }

        if(dp[idx][pcolor][tar]!=-1) return dp[idx][pcolor][tar];

        int ans = 1e8;
        if(h[idx]!=0)
        {
            if(h[idx]==pcolor) ans = min(ans,func(idx+1,pcolor,tar,h,c));
            else
            {
                if(tar>0) ans = min(ans,func(idx+1,h[idx],tar-1,h,c));
                else ans = 1e8;
            }
        }

        else
        {
            for(int i=1; i<=n; i++)
            {
                if(i==pcolor) ans = min(ans,func(idx+1,pcolor,tar,h,c)+c[idx][i-1]);
                else if(tar>0) ans = min(ans,func(idx+1,i,tar-1,h,c)+c[idx][i-1]);
            }
        }

        return dp[idx][pcolor][tar] = ans;
    }

    int minCost(vector<int>& h, vector<vector<int>>& c, int M, int N, int tar) 
    {
        n = N; m = M;
        memset(dp,-1,sizeof(dp));
        int ans = func(0,0,tar,h,c);

        return (ans>=1e8 ? -1 : ans);
    }
};
