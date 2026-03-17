#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <vector>
using namespace std;

// Global array to avoid memory allocation overhead. Max height limit is 10^5.
int freq[100005]; 

class Solution {
public:  
    static int largestSubmatrix(vector<vector<int>>& matrix) {
        const int m = matrix.size();
        const int n = matrix[0].size();
        int area = 0;
        
        // Process row 0
        int* prev = matrix[0].data();
        for (int j = 0; j < n; ++j) {
            area += prev[j];
        }
        
        if (m == 1) return area;

        // FAST PATH: Saves Time Limit Exceeded on matrices with only 1 column
        if (n == 1) {
            for (int i = 1; i < m; ++i) {
                int& x = matrix[i][0];
                x += -x & matrix[i-1][0];
                if (x > area) area = x;
            }
            return area;
        }

        // Process the rest of the rows
        for (int i = 1; i < m; ++i) {
            int* curr = matrix[i].data();
            int maxH = 0;
            int non_zero_count = 0; // Count columns with height > 0
            
            for (int j = 0; j < n; ++j) {
                int val = curr[j];
                val += -val & prev[j]; // Branchless trick
                curr[j] = val; 
                
                if (val > 0) {
                    freq[val]++;
                    non_zero_count++;
                    if (val > maxH) maxH = val;
                }
            }
            
            int acc = 0;
            for (int x = maxH; x > 0; --x) {
                int count = freq[x];
                if (count > 0) {
                    acc += count;
                    int current_area = acc * x;
                    if (current_area > area) area = current_area;
                    
                    freq[x] = 0; // Self-cleaning array (No memset)
                    
                    // EARLY BREAK: If we have gathered all non-zero columns, stop immediately!
                    // This is the ultimate guard against TLE on tall/narrow matrices.
                    if (acc == non_zero_count) break; 
                }
            }
            prev = curr; 
        }
        return area;
    }
};

// Fast I/O
static const auto init = []() { 
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    return 0;
}();
