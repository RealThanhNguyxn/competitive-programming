#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> closestPrimes(int left, int right) {
        // Step 1: Sieve of Eratosthenes up to 'right'
        vector<bool> isPrime(right + 1, true);
        if (right < 2) return {-1, -1};
        isPrime[0] = isPrime[1] = false;
        
        for (int i = 2; i * 1LL * i <= right; i++) {
            if (isPrime[i]) {
                for (int j = i * i; j <= right; j += i) {
                    isPrime[j] = false;
                }
            }
        }
        
        // Step 2: Collect primes in [left, right]
        vector<int> primes;
        for (int i = max(left, 2); i <= right; i++) {
            if (isPrime[i]) {
                primes.push_back(i);
            }
        }
        
        if (primes.size() < 2) return {-1, -1};
        
        // Step 3: Find closest adjacent pairs
        int bestDiff = INT_MAX;
        vector<int> answer = {-1, -1};
        for (int i = 1; i < (int)primes.size(); i++) {
            int diff = primes[i] - primes[i - 1];
            if (diff < bestDiff) {
                bestDiff = diff;
                answer[0] = primes[i - 1];
                answer[1] = primes[i];
            }
        }
        
        return answer;
    }
};
