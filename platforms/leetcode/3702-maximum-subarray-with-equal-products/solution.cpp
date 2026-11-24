class Solution {
public:
    int maxLength(vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        const int maxPossible = 2520 * 10;

        int bestLength = 0;

        for (int left = 0; left < n; ++left) {
            if (n - left <= bestLength) {
                break;
            }

            int product = 1;
            int currentGcd = 0;
            int currentLcm = 1;

            for (int right = left; right < n; ++right) {
                product *= nums[right];

                if (product > maxPossible) {
                    break;
                }

                currentGcd = std::gcd(currentGcd, nums[right]);
                currentLcm = currentLcm / std::gcd(currentLcm, nums[right]) * nums[right];

                if (product == currentGcd * currentLcm) {
                    bestLength = max(bestLength, right - left + 1);
                }
            }
        }

        return bestLength;
    }
};
