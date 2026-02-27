#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countDigitOne(int n) {
        long long ans = 0;
        long long pow10 = 1;

        while (pow10 <= n) {
            long long divisor = pow10 * 10;
            
            long long higher = n / divisor;
            long long current = (n / pow10) % 10;
            long long lower = n % pow10;

            // Add base count from full cycles
            ans += higher * pow10;

            // If current digit == 1 => add the partial remainder + 1
            if (current == 1) {
                ans += lower + 1;
            }
            // If current digit > 1 => add full block
            else if (current > 1) {
                ans += pow10;
            }

            pow10 *= 10;
        }
        
        return (int)ans;
    }
};
