#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int result = 0;
        
        for (int bit = 0; bit < 32; bit++) {
            int sum = 0;
            int mask = 1 << bit;
            
            for (int x : nums) {
                if (x & mask) {
                    sum++;
                }
            }
            
            // Add the bit if it's not divisible by 3
            if (sum % 3 != 0) {
                result |= mask;
            }
        }
        
        return result;
    }
};
