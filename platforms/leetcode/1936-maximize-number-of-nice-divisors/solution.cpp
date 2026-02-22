static constexpr int MOD = 1e9 + 7;
static inline long long modPow(long long base , long long exp) {
    long long res = 1;
    while(exp){
        if(exp & 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return res;
}
class Solution {
private:
public:
    int maxNiceDivisors(int primeFactors) {
        if(primeFactors < 4) return primeFactors;
        if(primeFactors % 3 == 0) return modPow(3 , primeFactors / 3);
        if(primeFactors % 3 == 1) return (modPow(3 , primeFactors / 3 - 1) * 4) % MOD;
        return (modPow(3 , primeFactors / 3) * 2) % MOD;
    }
};
