// Disable I/O synchronization for faster execution and lower memory overhead
auto init = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}();

class Solution {
public:
    // Pass by reference to prevent string copying
    int minOperations(string& s) {
        int count = 0;
        int n = s.length();
        
        for (int i = 0; i < n; i++) {
            // Check against Pattern 0 using bitwise AND for micro-optimization
            if (s[i] - '0' != (i & 1)) {
                count++;
            }
        }
        
        return min(count, n - count);
    }
};
