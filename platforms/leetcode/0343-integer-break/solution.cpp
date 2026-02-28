class Solution {
public:
    int integerBreak(int n) {
        // Must split n, so n=2 → 1×1=1, n=3 → 1×2=2
        if (n == 2) return 1;
        if (n == 3) return 2;

        long long ans = 1;

        // Keep pulling out 3s while what remains is > 4
        // Stopping at 4: breaking 4 into 3+1 gives product 3, worse than keeping 4
        while (n > 4) {
            ans *= 3;
            n -= 3;
        }

        // Remainder is 2, 3, or 4 — safe to multiply directly
        ans *= n;
        return (int)ans;
    }
};
