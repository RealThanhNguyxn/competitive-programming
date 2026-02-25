class Solution {
public:
    vector<int> sortByBits(vector<int>& arr) {
        for (int &x : arr) x = (__builtin_popcount((unsigned)x) << 14) | x;
        sort(arr.begin(), arr.end());
        for (int &x : arr) x &= 16383;
        return std::move(arr);
    }
};
