#include <bits/stdc++.h>

using namespace std;

const long long MOD = 1000000007LL;
const int MAX_FACT = 4000;

long long modPow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) {
            result = result * base % MOD;
        }
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

vector<int> firstPrimes(int count) {
    const int limit = 8000;
    vector<bool> isPrime(limit + 1, true);
    isPrime[0] = false;
    isPrime[1] = false;
    for (int i = 2; i * i <= limit; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                isPrime[j] = false;
            }
        }
    }
    vector<int> primes;
    for (int i = 2; i <= limit && (int)primes.size() < count; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

vector<int> primes;
vector<long long> factorials;
vector<long long> invFactorials;
vector<long long> inverses;
vector<long long> invPrimeMinusOne;

void initPrecomputed() {
    primes = firstPrimes(1000);
    factorials.assign(MAX_FACT + 1, 1);
    for (int i = 1; i <= MAX_FACT; ++i) {
        factorials[i] = factorials[i - 1] * i % MOD;
    }
    invFactorials.assign(MAX_FACT + 1, 1);
    invFactorials[MAX_FACT] = modPow(factorials[MAX_FACT], MOD - 2);
    for (int i = MAX_FACT; i >= 1; --i) {
        invFactorials[i - 1] = invFactorials[i] * i % MOD;
    }
    inverses.assign(MAX_FACT + 2, 1);
    for (int i = 2; i <= MAX_FACT + 1; ++i) {
        inverses[i] = MOD - MOD / i * inverses[MOD % i] % MOD;
    }
    invPrimeMinusOne.assign(primes.size(), 1);
    for (size_t i = 0; i < primes.size(); ++i) {
        invPrimeMinusOne[i] = modPow(primes[i] - 1, MOD - 2);
    }
}

// F_d(p^e): iterated divisor sums of phi(p^k). Summing the binomial
// series in closed form gives
//   F_d(p^e) = (p^(e+d-1) - S) / (p-1)^(d-1),
//   S = sum_{s=0}^{d-2} C(e+d-1, s) (p-1)^s,
// equivalently sum_{u=0}^{e} C(e+d-1, u+d-1) (p-1)^u.
long long primePowerValue(int index, int e, int d) {
    long long p = primes[index];
    if (d == 1) {
        return modPow(p, e);
    }
    if (d - 1 <= e + 1) {
        long long binom = 1;
        long long power = 1;
        long long total = 0;
        for (int s = 0; s <= d - 2; ++s) {
            total = (total + binom * power) % MOD;
            binom = binom * (e + d - 1 - s) % MOD * inverses[s + 1] % MOD;
            power = power * (p - 1) % MOD;
        }
        long long leading = modPow(p, e + d - 1);
        long long denomInv = modPow(invPrimeMinusOne[index], d - 1);
        return (leading - total + MOD) % MOD * denomInv % MOD;
    }
    long long term = factorials[e + d - 1] * invFactorials[d - 1] % MOD
                     * invFactorials[e] % MOD;
    long long total = 0;
    for (int u = 0; u <= e; ++u) {
        total = (total + term) % MOD;
        term = term * (e - u) % MOD * inverses[u + d] % MOD * (p - 1) % MOD;
    }
    return total;
}

/*
 * Complete the 'divisorExploration' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER m
 *  2. INTEGER a
 *  3. INTEGER d
 */

int divisorExploration(int m, int a, int d) {
    // The root value is multiplicative in n, so multiply the
    // prime-power contributions F_d(p_i^(a+i)).
    long long result = 1;
    for (int i = 0; i < m; ++i) {
        result = result * primePowerValue(i, a + i + 1, d) % MOD;
    }
    return (int)result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ofstream fout(getenv("OUTPUT_PATH"));

    initPrecomputed();

    int q;
    cin >> q;
    for (int q_itr = 0; q_itr < q; ++q_itr) {
        int m;
        int a;
        int d;
        cin >> m >> a >> d;

        int result = divisorExploration(m, a, d);

        fout << result << "\n";
    }

    fout.close();

    return 0;
}
