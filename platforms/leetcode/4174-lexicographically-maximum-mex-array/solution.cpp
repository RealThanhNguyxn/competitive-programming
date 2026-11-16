class Solution {
    public:
    vector<int> maximumMEX(vector<int>& nums) {
    int size = int(nums.size());
    vector<int> frequencies(size + 1, 0);
    for (int value : nums) {
    if (value <= size) {
    ++frequencies[value];
    }
    }
    int mex = 0;
    while (mex <= size && frequencies[mex] > 0) {
    ++mex;
    }
    vector<int> seen(size + 1, 0);
    int stamp = 1;
    vector<int> result;
    result.reserve(size);
    int start = 0;
    while (start < size) {
    int currentMex = mex;
    if (currentMex == 0) {
    result.insert(result.end(), size - start, 0);
    break;
    }
    int needed = currentMex;
    int end = start;
    for (; end < size; ++end) {
    int value = nums[end];
    if (value < currentMex && seen[value] != stamp) {
    seen[value] = stamp;
    --needed;
    }
    if (value <= size && --frequencies[value] == 0 && value < mex) {
    mex = value;
    }
    if (needed == 0) {
    break;
    }
    }
    result.push_back(currentMex);
    start = end + 1;
    ++stamp;
    }
    return result;
    }
    };
