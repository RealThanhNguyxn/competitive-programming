#include <vector>
using namespace std;

class Solution {
public:
    vector<int> smallerNumbersThanCurrent(vector<int>& nums) {
        int cnt[101] = {0};

        for (int x : nums) cnt[x]++;

        // prefix: cnt[v] will become how many numbers <= v
        for (int v = 1; v <= 100; v++) cnt[v] += cnt[v - 1];

        vector<int> ans;
        ans.reserve(nums.size());
        for (int x : nums) {
            ans.push_back(x == 0 ? 0 : cnt[x - 1]); // numbers < x
        }
        return ans;
    }
};

