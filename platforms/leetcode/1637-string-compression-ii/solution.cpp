class Solution {
public:
    int memo[105][105];
    string s;
    int n;

    int encLen(int c){
        if(c==1) return 1;
        if(c<10) return 2;
        if(c<100) return 3;
        return 4;
    }

    int dp(int i,int k){
        if(k<0) return 1e9;
        if(i>=n || n-i<=k) return 0;
        int &res=memo[i][k];
        if(res!=-1) return res;

        int ans=dp(i+1,k-1);

        int cnt=0,del=0;
        for(int j=i;j<n;j++){
            if(s[j]==s[i]) cnt++;
            else if(++del>k) break;

            ans=min(ans, encLen(cnt)+dp(j+1,k-del));
        }

        return res=ans;
    }

    int getLengthOfOptimalCompression(string s,int k){
        this->s=s;
        n=s.size();
        memset(memo,-1,sizeof(memo));
        return dp(0,k);
    }
};
