class Solution {
    public:
    int longestSubarray(vector<int>& nums, int k) {
    int n = (int)nums.size();
    vector<int> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) {
    prefix[i + 1] = (prefix[i] + nums[i]) % k;
    if (prefix[i + 1] < 0) {
    prefix[i + 1] += k;
    }
    }
    vector<int> firstPos(k, -1);
    vector<int> order;
    order.reserve(k);
    vector<int> bestLeft(k, INT_MAX);
    vector<int> processed(k, 0);
    int answer = 0;
    for (int r = 0; r <= n; ++r) {
    if (r > 0) {
    int d = (int)(((2LL * nums[r - 1]) % k + k) % k);
    for (int idx = processed[d]; idx < (int)order.size(); ++idx) {
    int q = order[idx];
    int target = q + d;
    if (target >= k) {
    target -= k;
    }
    bestLeft[target] = min(bestLeft[target], firstPos[q]);
    }
    processed[d] = (int)order.size();
    }
    int current = prefix[r];
    if (firstPos[current] != -1) {
    answer = max(answer, r - firstPos[current]);
    }
    if (bestLeft[current] != INT_MAX) {
    answer = max(answer, r - bestLeft[current]);
    }
    if (firstPos[current] == -1) {
    firstPos[current] = r;
    order.push_back(current);
    }
    }
    return answer;
    }
    };
