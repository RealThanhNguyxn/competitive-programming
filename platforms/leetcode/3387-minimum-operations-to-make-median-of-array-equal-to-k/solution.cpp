class Solution {
public:
    long long minOperationsToMakeMedianK(vector<int>& A, int k) {
        long long res = 0, n = A.size();
        sort(A.begin(), A.end());
        for (int i = 0; i <= A.size() / 2; ++i)
            res += max(0, A[i] - k);
        for (int i = n / 2; i < n; ++i)
            res += max(0, k - A[i]);
        return res;
    }
};
