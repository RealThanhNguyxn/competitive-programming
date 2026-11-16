class Solution {
public:
    double minimumAverage(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        double minimum = numeric_limits<double>::max();
        int left = 0;
        int right = (int)nums.size() - 1;
        while (left < right) {
            double average = (nums[left] + nums[right]) / 2.0;
            minimum = min(minimum, average);
            left++;
            right--;
        }
        return minimum;
    }
};
