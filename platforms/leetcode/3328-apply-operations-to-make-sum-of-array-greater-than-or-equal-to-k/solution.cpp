class Solution {
public:
    int minOperations(int k) {
        int minOperationsNeeded = INT_MAX;
        for(int operations = 1; operations <= k; operations++) {
            int groups = ceil(k / (operations * 1.0));
            minOperationsNeeded = min(minOperationsNeeded, operations - 2 + groups);
        }
        return minOperationsNeeded;
    }
};
