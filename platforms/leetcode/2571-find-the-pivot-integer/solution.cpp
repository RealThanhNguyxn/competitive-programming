class Solution {
public:
    int pivotInteger(int n) {
        long long y = (1LL * n * n + n) / 2; // compute (n^2 + n)/2
        long long x = sqrt(y);
        return (x * x == y) ? (int)x : -1;
    }
};
