class Solution {
public:
    int maximumPrimeDifference(vector<int>& nums) {
        // Since nums[i] <= 100, just sieve up to 100
        const int MAX_VAL = 100;
        vector<bool> isPrime = sieve(MAX_VAL + 1);

        int firstPrimeIdx = -1;
        int lastPrimeIdx = -1;

        for (int i = 0; i < nums.size(); ++i) {
            if (isPrime[nums[i]]) {
                if (firstPrimeIdx == -1) {
                    firstPrimeIdx = i;
                }
                lastPrimeIdx = i;
            }
        }

        // Guaranteed at least one prime exists so lastPrimeIdx >= firstPrimeIdx
        return lastPrimeIdx - firstPrimeIdx;
    }

private:
    vector<bool> sieve(int n) {
        vector<bool> isPrime(n, true);
        if (n > 0) isPrime[0] = false;
        if (n > 1) isPrime[1] = false;
        for (int i = 2; i * i < n; ++i) {
            if (isPrime[i]) {
                for (int j = i * i; j < n; j += i) {
                    isPrime[j] = false;
                }
            }
        }
        return isPrime;
    }
};
