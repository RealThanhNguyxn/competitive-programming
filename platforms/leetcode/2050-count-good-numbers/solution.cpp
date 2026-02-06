class Solution {
public:
    long long mod = 1e9 + 7;

    long long fastpow(long long base, long long expo){
        if (expo == 0) return 1;

        long long half = fastpow(base, expo / 2);
        long long res = (half * half) % mod;
        if (expo % 2 == 1) res = (res * base) % mod;
        return res;
    }
    int countGoodNumbers(long long n) {
        long long ans, eposcnt = (n+1)/2, oposcnt = n/2;

        ans = fastpow(5, eposcnt) * fastpow(4, oposcnt) % mod;
        return ans;
    }
};
