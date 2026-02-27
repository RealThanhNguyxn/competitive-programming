class Solution {
public:
    int findKthNumber(int n, int k) {
        long curr = 1;
        k--;  // Because we start at 1 already

        while (k > 0) {
            long steps = countSteps(curr, curr + 1, n);
            if (k >= steps) {
                // Skip the entire subtree
                k -= steps;
                curr += 1;
            } else {
                // Go deeper into subtree
                k -= 1;
                curr *= 10;
            }
        }
        return (int)curr;
    }

private:
    // Count numbers in the lexicographical range [curr, next)
    long countSteps(long curr, long next, int n) {
        long step = 0;
        while (curr <= n) {
            step += min((long)n + 1, next) - curr;
            curr *= 10;
            next *= 10;
        }
        return step;
    }
};
