class Solution {
public:

    // int rec(vector<vector<int>>& nums , int x1, int y1 ,int y2 , vector<vector<vector<int>>>& dp){
    //     int n = nums.size();
        
    //     int x2 = x1+ y1-y2;

    //     int add =0;
    //     if(x1>=n || x2>=n ||y1>=n || y2>=n || nums[x1][y1]==-1 || nums[x2][y2]==-1)return INT_MIN;

    //     if(dp[x1][y1][y2]!=-1)return dp[x1][y1][y2];

    //     if(x1==n-1 && y1 ==n-1)return nums[x1][y1];

    //     int res = 0;

    //     if(y1==y2 && x1==x2){
    //         if(nums[x1][y1])res++;
    //     }
    //     else{
    //         if(nums[x1][y1])res++;
    //         if(nums[x2][y2])res++;
    //     }
        
    //     int temp = max(rec(nums,x1+1,y1,y2,dp) , rec(nums,x1+1,y1,y2+1,dp));
    //     temp = max(temp,max(rec(nums,x1,y1+1,y2+1,dp) , rec(nums,x1,y1+1,y2,dp)));

    //     if(temp==INT_MIN)return dp[x1][y1][y2] =  INT_MIN;
    //     return dp[x1][y1][y2] = res+temp;
    // }
    
    int cherryPickup(vector<vector<int>>& nums) {
        int n = nums.size();

        vector<vector<vector<int>>>dp(n+1,vector<vector<int>>(n+1,vector<int>(n+1,INT_MIN)));

        for(int x1 = n-1 ; x1 >=0 ; x1-- ){
            for(int y1 = n-1 ; y1 >=0 ; y1-- ){
                for(int y2 = 0 ; y2 <=y1 ; y2++){
                    int x2 = x1+ y1-y2;

                    int add =0;
                    if(x1>=n || x2>=n ||y1>=n || y2>=n || nums[x1][y1]==-1 || nums[x2][y2]==-1)continue;

                    if(x1==n-1 && y1 ==n-1){
                        dp[x1][y1][y2] =  nums[x1][y1];
                        continue;
                    }

                    int res = 0;

                    if(y1==y2 && x1==x2){
                        if(nums[x1][y1])res++;
                    }
                    else{
                        if(nums[x1][y1])res++;
                        if(nums[x2][y2])res++;
                    }
                    
                    int temp = max(dp[x1+1][y1][y2] , dp[x1+1][y1][y2+1]);
                    temp = max(temp,max(dp[x1][y1+1][y2+1] ,dp[x1][y1+1][y2] ));

                    if(temp==INT_MIN)continue;
                    dp[x1][y1][y2] = res+temp;
                }
            }
        }


        int ans = dp[0][0][0];
        if(ans==INT_MIN)return 0;
        return ans;
    }
};
