class Solution {
public:
    typedef long long ll;
    typedef pair<ll, ll> p;
    vector<long long> findMaxSum(vector<int>& nums1, vector<int>& nums2, int k) {
        priority_queue<ll, vector<ll>, greater<ll>> pq;
        vector<p> nums;
        vector<ll> ans(nums1.size(), 0);
        ll sum = 0;

        for(int i = 0; i < nums1.size(); i++) {
            nums.push_back({nums1[i], i});
        }

        sort(nums.begin(), nums.end());

        ans[nums[0].second] = 0;
        pq.push(nums2[nums[0].second]);
        sum += nums2[nums[0].second];

        for(int i = 1; i < nums.size(); i++) {
            if(nums[i].first == nums[i - 1].first) {
                pq.push(nums2[nums[i].second]);
                ans[nums[i].second] = ans[nums[i - 1].second];
                sum += nums2[nums[i].second];
            } else {
                pq.push(nums2[nums[i].second]);
                ans[nums[i].second] = sum;
                sum += nums2[nums[i].second];
            }

            while(pq.size() > k) {
                sum -= pq.top();
                pq.pop();
            }

        }
        return ans;
    }
};
