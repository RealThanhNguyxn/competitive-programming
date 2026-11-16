class Solution {
public:
    vector<int> maxPrimeSubset(int n, int s) {
        vector<int> primes = sievePrimes(n);
        int primeCount = primes.size();
        const int unreachable = 1000000;
        vector<vector<int>> minimumCount(primeCount + 1,
                                         vector<int>(s + 1, unreachable));
        minimumCount[primeCount][0] = 0;
        for (int index = primeCount - 1; index >= 0; index--) {
            for (int sum = 0; sum <= s; sum++) {
                int best = minimumCount[index + 1][sum];
                if (sum >= primes[index] &&
                    minimumCount[index + 1][sum - primes[index]] <
                        unreachable) {
                    best = min(
                        best, 1 + minimumCount[index + 1][sum - primes[index]]);
                }
                minimumCount[index][sum] = best;
            }
        }
        int bestSum = 0;
        for (int sum = s; sum >= 1; sum--) {
            if (minimumCount[0][sum] < unreachable) {
                bestSum = sum;
                break;
            }
        }
        if (bestSum == 0) {
            return {};
        }
        vector<int> answer;
        int remaining = bestSum;
        int remainingCount = minimumCount[0][bestSum];
        for (int index = 0; index < primeCount; index++) {
            int prime = primes[index];
            if (prime <= remaining &&
                minimumCount[index + 1][remaining - prime] ==
                    remainingCount - 1) {
                answer.push_back(prime);
                remaining -= prime;
                remainingCount--;
            }
        }
        return answer;
    }

private:
    vector<int> sievePrimes(int n) {
        vector<bool> isPrime(n + 1, true);
        if (n >= 0) {
            isPrime[0] = false;
        }
        if (n >= 1) {
            isPrime[1] = false;
        }
        for (int i = 2; i * i <= n; i++) {
            if (isPrime[i]) {
                for (int j = i * i; j <= n; j += i) {
                    isPrime[j] = false;
                }
            }
        }
        vector<int> primes;
        for (int i = 2; i <= n; i++) {
            if (isPrime[i]) {
                primes.push_back(i);
            }
        }
        return primes;
    }
};
