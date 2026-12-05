class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        vector<vector<int>> ans;
        if (nums1.empty() || nums2.empty() || k <= 0) return ans;

        // min-heap: (sum, i, j)
        auto cmp = [&](const array<int,3>& a, const array<int,3>& b) {
            return a[0] > b[0];
        };
        priority_queue<array<int,3>, vector<array<int,3>>, decltype(cmp)> pq(cmp);

        // initialize: pair nums1[i] with nums2[0], up to k entries
        for (int i = 0; i < (int)nums1.size() && i < k; ++i) {
            pq.push({nums1[i] + nums2[0], i, 0});
        }

        // extract k smallest
        while (!pq.empty() && (int)ans.size() < k) {
            auto [sum, i, j] = pq.top();
            pq.pop();
            ans.push_back({nums1[i], nums2[j]});

            // push next pair in this row (i, j+1)
            if (j + 1 < (int)nums2.size()) {
                pq.push({nums1[i] + nums2[j+1], i, j+1});
            }
        }
        return ans;
    }
};
