class Solution {
public:
    vector<long long> distance(vector<int>& nums) {
        int n = (int)nums.size();

        vector<long long> ans(n);

        //sorted bucket of indices by elements.
        map<int, set<int>> h;

        for(int i=0;i<n;i++){
            //compute buckets
            h[nums[i]].insert(i);
        }
        for(auto [x,y]: h){
            //bucket size
            long long sz = (int)y.size();

            //Compute prefix sum for current bucket.
            vector<long long> p(sz);
            long long i=0;
            for(auto z: y){
                if(i==0){
                    p[i]=z;
                    ++i;
                    continue;
                }
                p[i]=p[i-1]+z;
                ++i;
            }

            //Apply formula
            i=0;
            for(auto z: y){

                //Edge case
                if(i==0){
                    ans[z]=p[sz-1]-(sz-i)*z;
                    ++i;
                    if(sz==1)
                        ans[z]=0;
                    continue;
                }

                //Formula
                ans[z] = -p[i]+(i+1)*z+p[sz-1]-p[i-1]-(sz-i)*z;

                //When bucket size is 1, our answer is 0.
                if(sz==1)
                    ans[z]=0;

                ++i;
            }
        }
        return ans;
    }
};
