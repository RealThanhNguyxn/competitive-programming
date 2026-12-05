#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

void solve() {
    string s;
    cin >> s;
    
    int n = s.length();
    vector<int> z(n, 0);
    
    int l = 0, r = 0;
    long long total_similarity = n; // The string's similarity with itself is always N
    
    // Z-Algorithm: Compute Z-array in strict O(N)
    for (int i = 1; i < n; ++i) {
        // If i is within the current rightmost matched window, copy the previously computed Z value
        if (i <= r) {
            z[i] = min(r - i + 1, z[i - l]);
        }
        
        // Expand the window matching the prefix
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        
        // Update the rightmost matched window boundaries
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
        
        // Add the similarity of the suffix starting at index i
        total_similarity += z[i];
    }
    
    cout << total_similarity << "\n";
}

int main() {
    // Esport-level Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    
    return 0;
}
