class Solution {
public:
    int uniqueXorTriplets(std::vector<int>& nums) {
        int n = nums.size();
        if (n == 1 || n == 2) {
            return n; }
        return std::pow(2, static_cast<int>(std::log2(n)) + 1); }
};
