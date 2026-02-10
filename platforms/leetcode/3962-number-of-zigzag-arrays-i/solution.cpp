const int MOD = 1e9 + 7;
int dp[2001][2001][2];
class Solution {
public:
    int zigZagArrays(int n, int l, int r) {

        for(int num=l; num<=r; num++){
            dp[0][num][0] = dp[0][num][1] = 1;
        }

        for(int i=1; i<n; i++){
             // compuing pf_sum for i-1 row th 
            vector<int> pf0(r+1, 0);
            vector<int> pf1(r+1, 0); 
            for(int k=l; k<=r; k++){
                pf0[k] += (pf0[k-1]%MOD + dp[i-1][k][0]%MOD)%MOD;
                pf1[k] += (pf1[k-1]%MOD + dp[i-1][k][1]%MOD)%MOD;
            }
            for(int num = l; num<=r; num++){
                //for(int j=l; j<num; j++) dp[i][num][0] += dp[i-1][j][1]%MOD;
                dp[i][num][0] = (MOD + pf1[num-1] - pf1[l-1])%MOD;
                //for(int j=num+1; j<=r; j++) dp[i][num][1] += dp[i-1][j][0]%MOD;
                dp[i][num][1] = (MOD + pf0[r] - pf0[num])%MOD;
            }
        }

        long long res = 0;
        for(int num=l; num<=r; num++) res+=(dp[n-1][num][0]%MOD + dp[n-1][num][1]%MOD)%MOD;
        return res%MOD;
    }
};
