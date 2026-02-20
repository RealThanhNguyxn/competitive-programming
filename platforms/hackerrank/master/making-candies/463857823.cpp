#pragma GCC optimize("O3,unroll-loops")

#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

long long solve(long long m, long long w, long long p, long long n) {
    long long passes = 0;
    long long candies = 0;
    long long ans = 2000000000000000000LL; // 2 * 10^18 (Safe Infinity)
    
    while (candies < n) {
        // STRICT OVERFLOW GUARD (Ceiling Division)
        // Mathematically exact equivalent of: m * w >= n
        if (m >= (n + w - 1) / w) {
            ans = min(ans, passes + 1);
            break;
        }
        
        // Since the guard above didn't break, m * w is strictly < n
        // Therefore, cur_m_w will NEVER overflow a 64-bit long long!
        long long cur_m_w = m * w; 
        long long rem_candies = n - candies;
        long long step = (rem_candies + cur_m_w - 1) / cur_m_w; 
        
        // Update the best answer if we decide to stop buying and just wait
        ans = min(ans, passes + step);
        
        // If we are exactly 1 day away, buying upgrades won't help us finish faster
        if (step <= 1) {
            break;
        }
        
        if (candies < p) {
            // Fast-forward to the day we can afford an upgrade
            long long wait = (p - candies + cur_m_w - 1) / cur_m_w;
            passes += wait;
            candies += wait * cur_m_w;
        } else {
            // We have enough candies, buy the MAXIMUM possible upgrades
            long long buy = candies / p;
            candies %= p;
            
            // Greedy: Prioritize balancing M and W to maximize the product M * W
            long long diff = abs(m - w);
            if (buy <= diff) {
                if (m < w) m += buy; 
                else w += buy;
            } else {
                if (m < w) m += diff; 
                else w += diff;
                
                buy -= diff;
                // If M and W are balanced, distribute the remaining upgrades equally
                m += buy / 2;
                w += buy - buy / 2;
            }
            
            passes++;
            
            // Second strict guard to prevent overflow when adding to candies
            if (m >= (n + w - 1) / w) {
                candies = n; 
            } else {
                candies += m * w;
            }
        }
    }
    
    // Final check to handle edge cases where loop completes exactly on target
    if (candies >= n) {
        ans = min(ans, passes);
    }
    
    return ans;
}

int main() {
    // Esport-level Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    long long m, w, p, n;
    if (cin >> m >> w >> p >> n) {
        cout << solve(m, w, p, n) << "\n";
    }
    
    return 0;
}
