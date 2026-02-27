class Solution {
public:
    int kConcatenationMaxSum(vector<int>& arr, int k) {
        const int MOD = 1'000'000'007;
        long totalSum = 0;
        for (int x : arr) totalSum += x;
        
        // Kadane on up to two copies
        long best = kadane(arr, (k == 1 ? 1 : 2));
        
        // If totalSum positive and k > 2, add middle full arrays
        if (k > 2 && totalSum > 0) {
            best = best + (totalSum * (k - 2));
        }
        
        // We are allowed to choose empty subarray (sum = 0)
        long ans = max(0L, best) % MOD;
        return (int)ans;
    }
    
private:
    int kadane(const vector<int>& arr, int copies) {
        long maxEnding = 0, maxSoFar = 0;
        int n = arr.size();
        for (int i = 0; i < n * copies; ++i) {
            int val = arr[i % n];
            maxEnding = max((long)val, maxEnding + val);
            maxSoFar = max(maxSoFar, maxEnding);
        }
        return (int)maxSoFar;
    }
};
