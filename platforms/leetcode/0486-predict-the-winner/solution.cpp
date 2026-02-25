class Solution {
public:
    long long rec(int man,int low, int high,vector<vector<vector<long long>>>&dp,vector<int>&piles){
        if(high<low) return 0;
        if(dp[man][low][high]!=-1) return dp[man][low][high];
        if(low==high) return dp[man][low][high]=(man==0 ? piles[low]:0);
        if(man){
            return dp[man][low][high]=min(rec(man^1,low+1,high,dp,piles),rec(man^1,low,high-1,dp,piles));
        }
        return dp[man][low][high]=max(piles[low]+rec(man^1,low+1,high,dp,piles),piles[high]+rec(man^1,low,high-1,dp,piles));
    }
    bool predictTheWinner(vector<int>& piles) {
        int n=piles.size();
        int tot=accumulate(piles.begin(),piles.end(),0);
        vector<vector<vector<long long>>>dp(2,vector<vector<long long>>(n+1,vector<long long>(n+1,-1)));
        long long z=rec(0,0,n-1,dp,piles);
        cout<<z<<endl;
        if(z>=((tot+1)/2)) return true;
        return false;
    }
};
