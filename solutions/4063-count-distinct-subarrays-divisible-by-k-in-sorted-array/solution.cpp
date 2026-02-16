class Solution {
public:
    long long numGoodSubarrays(vector<int>& nums, int k) {
        long long sum = 0;
        
        unordered_map<long long,int>mp;
        mp[0] = 1;
        
        int n = nums.size();
        long long ans = 0;
        for(int i = 0;i<n;i++){
            sum += nums[i];
            int req = sum %k;
            ans += mp[req];
            mp[req]++;
        }

        int i = 1;
        long long cnt = 1;
        long long repeated = 0;
        while(i < n){
            if(nums[i] == nums[i-1]){
                cnt++;
            }
            else{
                int val = nums[i-1];
                for(long long t = 1;t<=cnt;t++){
                    if((1LL*val*t)%k == 0){
                        repeated += cnt - t;
                    }
                }
                cnt = 1;
            }
            i++;
        }

        long long val = nums[n-1]; 
        for(long long t = 1;t<=cnt;t++){
            if((1LL*val*t)%k == 0){
                repeated += cnt - t;
            }
        }
        
        return ans - repeated;
    }
};
