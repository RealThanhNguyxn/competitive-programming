class Solution {
public:
    int minCost(int n, vector<int>& arr) {
        int sz = arr.size()+2;
        sort(arr.begin(), arr.end());
        arr.insert(arr.begin(), 0);
        arr.push_back(n);

        vector<vector<int>> dp(sz , vector<int> (sz , 0));
        for(int i = n-2; i >= 0; --i){
            for(int j = i+1; j < sz; ++j){
                int mini = INT_MAX;
                for(int p = i+1; p < j; ++p){
                    mini = min(mini, dp[i][p]+dp[p][j]+arr[j]-arr[i]);
                }
                if(mini == INT_MAX) mini = 0;
                dp[i][j] = mini;
            }
        }

        return dp[0][sz-1];
    }
};
