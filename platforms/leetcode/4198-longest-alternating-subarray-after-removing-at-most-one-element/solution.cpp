class Solution {
public:
    int longestAlternating(vector<int>& nums) {
        int n = nums.size();
        vector<int> LtoRg(n, 1);
        vector<int> LtoRl(n, 1);

        for (int i=1; i<n; i++){
            if (nums[i] > nums[i-1]){
                LtoRg[i] = LtoRl[i-1] + 1;
            }
            else if (nums[i] < nums[i-1]){
                LtoRl[i] = LtoRg[i-1] + 1;
            }
        }

        int ans = 1;
        for (int i=0; i<n; i++){
            ans = max(ans, max(LtoRg[i], LtoRl[i]));
        }

        vector<int> RtoLg(n, 1);
        vector<int> RtoLl(n, 1);

        for (int i=n-2; i>=0; i--){
            if (nums[i] > nums[i+1]){
                RtoLg[i] = RtoLl[i+1] + 1;
            }
            else if (nums[i] < nums[i+1]){
                RtoLl[i] = RtoLg[i+1] + 1;
            }
        }

        for (int i=1; i<n-1; i++){
            if (nums[i-1] < nums[i+1]){
                ans = max(ans, LtoRl[i-1] + RtoLg[i+1]);
            }
            else if (nums[i-1] > nums[i+1]){
                ans = max(ans, LtoRg[i-1] + RtoLl[i+1]);
            }
        }
        return ans;
    }
};
