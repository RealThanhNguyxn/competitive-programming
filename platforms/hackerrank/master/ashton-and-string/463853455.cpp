#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Suffix Array + LCP Array construction in O(N log N)
struct SuffixArray {
    string S;
    int n;
    vector<int> sa, rnk, lcp;

    SuffixArray(const string& s) {
        S = s + '$'; // Append sentinel to strictly break cyclic shifts
        n = S.length();
        sa.resize(n); rnk.resize(n); lcp.resize(n);
        build_sa(); 
        build_lcp();
    }

    void build_sa() {
        int max_alpha = 256;
        vector<int> c(max(n, max_alpha), 0), p(n);
        for (int i = 0; i < n; i++) c[S[i]]++;
        for (int i = 1; i < max_alpha; i++) c[i] += c[i - 1];
        for (int i = n - 1; i >= 0; i--) p[--c[S[i]]] = i;

        vector<int> cn(n);
        cn[p[0]] = 0;
        int classes = 1;
        for (int i = 1; i < n; i++) {
            if (S[p[i]] != S[p[i - 1]]) classes++;
            cn[p[i]] = classes - 1;
        }

        vector<int> pn(n);
        for (int h = 0; (1 << h) < n; h++) {
            for (int i = 0; i < n; i++) {
                pn[i] = p[i] - (1 << h);
                if (pn[i] < 0) pn[i] += n;
            }
            fill(c.begin(), c.begin() + classes, 0);
            for (int i = 0; i < n; i++) c[cn[pn[i]]]++;
            for (int i = 1; i < classes; i++) c[i] += c[i - 1];
            for (int i = n - 1; i >= 0; i--) p[--c[cn[pn[i]]]] = pn[i];

            vector<int> cn_new(n);
            cn_new[p[0]] = 0;
            classes = 1;
            for (int i = 1; i < n; i++) {
                pair<int, int> cur = {cn[p[i]], cn[(p[i] + (1 << h)) % n]};
                pair<int, int> prev = {cn[p[i - 1]], cn[(p[i - 1] + (1 << h)) % n]};
                if (cur != prev) classes++;
                cn_new[p[i]] = classes - 1;
            }
            cn = cn_new;
            if (classes == n) break; // Early exit if fully sorted
        }
        sa = p;
        for(int i = 0; i < n; i++) rnk[sa[i]] = i;
    }

    void build_lcp() {
        int k = 0;
        lcp.assign(n, 0);
        for (int i = 0; i < n - 1; i++) { // Skip the '$' sentinel
            int pi = rnk[i];
            if (pi == 0) { k = 0; continue; }
            int j = sa[pi - 1];
            while (i + k < n && j + k < n && S[i + k] == S[j + k]) k++;
            lcp[pi] = k;
            if (k > 0) k--;
        }
    }
};

void solve() {
    string s;
    long long K; // K can exceed 32-bit integer limits
    cin >> s >> K;
    
    int original_n = s.length();
    SuffixArray sa(s);
    
    // sa.sa[0] is always the '$' sentinel. We process valid suffixes from 1 to original_n.
    for (int i = 1; i <= original_n; i++) {
        long long min_L = sa.lcp[i] + 1; // Start length for new distinct substrings
        long long max_L = original_n - sa.sa[i]; // Max length of current suffix
        
        if (min_L > max_L) continue;
        
        // Sum of an arithmetic progression to calculate total characters added by this suffix
        long long count = max_L - min_L + 1;
        long long sum_lengths = count * (min_L + max_L) / 2;
        
        if (K > sum_lengths) {
            K -= sum_lengths; // Skip all substrings of this suffix in O(1)
            continue;
        }
        
        // If we reach here, the target character is within the current suffix's substrings
        // Binary search the exact substring length L
        long long low = min_L, high = max_L, ans_L = min_L;
        while (low <= high) {
            long long mid = low + (high - low) / 2;
            long long c_mid = mid - min_L + 1;
            long long s_mid = c_mid * (min_L + mid) / 2;
            
            if (s_mid >= K) {
                ans_L = mid;
                high = mid - 1; // Try to find an earlier match
            } else {
                low = mid + 1;  // Need a longer substring length
            }
        }
        
        // Calculate characters generated before the exact matching length
        long long prev_c = ans_L - 1 - min_L + 1;
        long long prev_s = 0;
        if (prev_c > 0) {
            prev_s = prev_c * (min_L + ans_L - 1) / 2;
        }
        
        // Find the remaining offset and print the exact character
        long long rem = K - prev_s;
        cout << s[sa.sa[i] + rem - 1] << "\n";
        return;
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
