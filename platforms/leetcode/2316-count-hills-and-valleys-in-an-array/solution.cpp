class Solution {
    public:
    int countHillValley(vector<int>& nums) {
    vector<int> compressed;
    compressed.reserve(nums.size());
    for (int x : nums) {
    if (compressed.empty() || x != compressed.back()) {
    compressed.push_back(x);
    }
    }
    int count = 0;
    for (int i = 1; i + 1 < (int)compressed.size(); ++i) {
    if (compressed[i] > compressed[i - 1] && compressed[i] > compressed[i + 1]) {
    ++count;
    } else if (compressed[i] < compressed[i - 1] && compressed[i] < compressed[i + 1]) {
    ++count;
    }
    }
    return count;
    }
    };
