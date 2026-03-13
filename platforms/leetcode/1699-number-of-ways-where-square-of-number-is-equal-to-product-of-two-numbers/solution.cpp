class Solution {
public:
    int numTriplets(vector<int>& nums1, vector<int>& nums2) {
        int ans=0;
        unordered_map<long long,int>cnt1,cnt2;
        for(int i=0;i<nums1.size();i++){
            for(int j=0;j<nums1.size();j++){
                if(i!=j) cnt1[1LL*nums1[i]*nums1[j]]++;
            }
        }
        for(int i=0;i<nums2.size();i++){
            for(int j=0;j<nums2.size();j++){
                if(i!=j) cnt2[1LL*nums2[i]*nums2[j]]++;
            }
        }
        for(auto &u:nums1){
            ans+=cnt2[1LL*u*u];
        }
        for(auto &u:nums2){
            ans+=cnt1[1LL*u*u];
        }
        return ans/2;
    }
};
