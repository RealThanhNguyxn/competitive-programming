// 1. Hardware-level Compiler Optimization (Vectorization & SIMD)
#pragma GCC optimize("O3", "unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>

using namespace std;

// 2. LeetCode Fast I/O Trick
auto init = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    return 'c';
}();

class Solution {
public:
    long long minNumberOfSeconds(int mountainHeight, vector<int>& workerTimes) {
        // 3. Sort array to bring the fastest workers (smallest w) to the front.
        // This makes total_reduced grow extremely fast, triggering the Early Exit sooner.
        sort(workerTimes.begin(), workerTimes.end());
        
        long long left = 1;
        long long min_w = workerTimes[0];
        
        // Upper bound: the fastest worker doing all the work alone
        long long right = min_w * (long long)mountainHeight * (mountainHeight + 1) / 2;
        long long ans = right;
        
        while (left <= right) {
            long long mid = left + (right - left) / 2;
            long long total_reduced = 0;
            
            for (int w : workerTimes) {
                // Calculate max height this worker can reduce in 'mid' seconds
                long long max_x = (long long)((sqrt(1.0 + 8.0 * ((double)mid / w)) - 1.0) / 2.0);
                total_reduced += max_x;
                
                // 4. EARLY EXIT - The most critical factor for runtime reduction!
                // If we've already reduced enough mountain, skip the remaining workers.
                if (total_reduced >= mountainHeight) {
                    break;
                }
            }
            
            if (total_reduced >= mountainHeight) {
                ans = mid;
                right = mid - 1; // Try to find a smaller valid time
            } else {
                left = mid + 1;  // Not enough time, search higher
            }
        }
        
        return ans;
    }
};
