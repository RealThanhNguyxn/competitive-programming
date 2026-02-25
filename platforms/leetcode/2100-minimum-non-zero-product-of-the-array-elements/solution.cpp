class Solution {
public:
    long long mod = 1e9+7;
    long long power(long long x,long long n){
        if (n == 0) return 1;
        x%=mod;
        if (n % 2 == 0)
            return power((x * x) % mod, n / 2);
        return (x * power(x, n - 1)) % mod;
    }
    int minNonZeroProduct(int p) {
        long long M = (1LL<<p)-1;
        long long exp = (M-1)/2;
        long long part = power(M - 1, exp);
        return (long long)((__int128)part * (M % mod) % mod);
    }
};
