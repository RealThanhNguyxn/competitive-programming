#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
typedef long long ll;
using namespace __gnu_pbds;
typedef tree<ll, null_type, greater_equal<ll>, rb_tree_tag, tree_order_statistics_node_update> PBDS;

class Solution {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = nums.size(), s = 0;
        PBDS st;
        st.insert(0);
        int ans = 0;
        for (ll i=0, sum = 0; i<n; i++) {
            sum += nums[i];
            ans += st.order_of_key(sum - upper - 1); //return the number of elements strictly less than (sum-upper-1)
            ans -= st.order_of_key(sum - lower);
            st.insert(sum);
        }
        return ans;
    }
};
