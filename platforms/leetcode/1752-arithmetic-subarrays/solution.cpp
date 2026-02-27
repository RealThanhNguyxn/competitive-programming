
class Solution {
public:
    vector<bool> checkArithmeticSubarrays(vector<int>& nums, vector<int>& l,
                                          vector<int>& r) {
        vector<bool> ans;

        for (int i = 0; i < l.size(); i++) {
            int start = l[i], end = r[i];
            int len = end - start + 1;

            int mn = INT_MAX, mx = INT_MIN;
            unordered_set<int> st;

            for (int j = start; j <= end; j++) {
                mn = min(mn, nums[j]);
                mx = max(mx, nums[j]);
                st.insert(nums[j]);
            }

            int d = (mx - mn) / (len - 1);

            if ((mx - mn) % (len - 1) != 0) {
                ans.push_back(false);
                continue;
            }

            bool ok = true;
            for (int t = 0; t < len; t++) {
                int val = mn + t * d;
                if (st.find(val) == st.end()) {
                    ok = false;
                    break;
                }
            }

            ans.push_back(ok);
        }
        return ans;
    }
};
