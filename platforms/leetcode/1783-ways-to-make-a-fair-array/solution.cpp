class Solution {
public:
    int waysToMakeFair(vector<int>& nums) {
        int n = nums.size();
        
        int totalEven = 0, totalOdd = 0;
        
        // Calculate total even and odd sums
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0)
                totalEven += nums[i];
            else
                totalOdd += nums[i];
        }
        
        int prefixEven = 0, prefixOdd = 0;
        int result = 0;
        
        for (int i = 0; i < n; ++i) {
            // Remove nums[i] from totals first
            if (i % 2 == 0)
                totalEven -= nums[i];
            else
                totalOdd -= nums[i];
            
            // After removal:
            // Elements before i keep parity
            // Elements after i flip parity
            
            int newEven = prefixEven + totalOdd;
            int newOdd  = prefixOdd  + totalEven;
            
            if (newEven == newOdd)
                ++result;
            
            // Add current element to prefix sums
            if (i % 2 == 0)
                prefixEven += nums[i];
            else
                prefixOdd += nums[i];
        }
        
        return result;
    }
};
