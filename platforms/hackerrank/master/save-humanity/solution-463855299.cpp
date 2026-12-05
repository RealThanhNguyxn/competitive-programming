#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Standard Z-Algorithm to compute exact prefix matches in O(Length)
vector<int> z_function(const string& s) {
    int n = s.length();
    vector<int> z(n, 0);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i <= r) {
            z[i] = min(r - i + 1, z[i - l]);
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

void solve() {
    string P, V;
    cin >> P >> V;

    int n = P.length();
    int m = V.length();

    // If the virus is longer than the patient's DNA, it's impossible to match
    if (m > n) {
        cout << "No Match!\n";
        return;
    }

    // Step 1: Z-array for the forward strings to find exact prefix matches (l1)
    string S1 = V + "$" + P;
    vector<int> Z1 = z_function(S1);

    // Step 2: Z-array for the reversed strings to find exact suffix matches (l2)
    string revP = P;
    reverse(revP.begin(), revP.end());
    string revV = V;
    reverse(revV.begin(), revV.end());

    string S2 = revV + "$" + revP;
    vector<int> Z2 = z_function(S2);

    vector<int> ans;
    
    // Step 3: Check every possible starting window of length m in the patient DNA
    for (int i = 0; i <= n - m; i++) {
        // Exact match length from the left side
        int l1 = Z1[m + 1 + i]; 
        
        // Exact match length from the right side 
        // We map the 0-based index i into the reversed string's perspective
        int l2 = Z2[m + 1 + (n - i - m)]; 
        
        // If the combined matching lengths leave at most 1 character unchecked
        if (l1 + l2 >= m - 1) {
            ans.push_back(i);
        }
    }

    // Output formatting according to problem constraints
    if (ans.empty()) {
        cout << "No Match!\n";
    } else {
        for (int i = 0; i < ans.size(); i++) {
            cout << ans[i] << (i + 1 == ans.size() ? "" : " ");
        }
        cout << "\n";
    }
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
