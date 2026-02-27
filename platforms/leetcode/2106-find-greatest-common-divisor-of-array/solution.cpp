class Solution {
public:
    int findGCD(vector<int>& nums) {
        int minVal = INT_MAX;
        int maxVal = INT_MIN;
        
        // Find min and max in the array
        for (int x : nums) {
            minVal = min(minVal, x);
            maxVal = max(maxVal, x);
        }
        
        // Euclidean algorithm for GCD
        while (minVal != 0) {
            int temp = maxVal % minVal;
            maxVal = minVal;
            minVal = temp;
        }
        
        return maxVal;
    }
};
