#include <cstdint>

class Solution {
public:
    int minimumPossibleSum(int n, int target) {
        constexpr int MOD = 1'000'000'007; 
        long long mid = target / 2;
        
        // Case 1: All required elements fall within the safe lower half
        if (n <= mid) {
            long long total_sum = (static_cast<long long>(n) * (n + 1)) / 2;
            return total_sum % MOD;
        }
        
        // Case 2: We need elements beyond the safe lower half
        long long sum_first_half = (mid * (mid + 1)) / 2;
        
        long long k = n - mid; // Remaining elements needed
        long long sum_second_half = (k * (2LL * target + k - 1)) / 2;
        
        return (sum_first_half + sum_second_half) % MOD;
    }
};
