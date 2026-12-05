#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;
const int MAXN = 100005;

// Global structures to prevent reallocation overhead across test cases
int pref[27][MAXN];
int nxt[MAXN][26];

// Precompute sum of L^d for all lengths and all d in [1..26] in exactly O(26 * MAXN)
void precompute() {
    for (int d = 1; d <= 26; ++d) {
        pref[d][0] = 0;
    }
    for (long long L = 1; L < MAXN; ++L) {
        long long p = 1;
        for (int d = 1; d <= 26; ++d) {
            p = (p * L) % MOD;
            pref[d][L] = (pref[d][L - 1] + p) % MOD;
        }
    }
}

// O(N log N) Scalable Suffix Array
struct SuffixArray {
    string S;
    int n;
    vector<int> sa, rnk, lcp;

    SuffixArray(const string& s) {
        S = s + '$'; // Sentinel strictly breaks bounds
        n = S.length();
        sa.resize(n); rnk.resize(n); lcp.resize(n);
        build_sa(); 
        build_lcp();
    }

    void build_sa() {
        int max_alpha = 256;
        vector<int> c(max(n, max_alpha), 0), p(n), pn(n), cn(n), cn_new(n);
        
        for (int i = 0; i < n; i++) c[(unsigned char)S[i]]++;
        for (int i = 1; i < max_alpha; i++) c[i] += c[i - 1];
        for (int i = n - 1; i >= 0; i--) p[--c[(unsigned char)S[i]]] = i;

        cn[p[0]] = 0;
        int classes = 1;
        for (int i = 1; i < n; i++) {
            if (S[p[i]] != S[p[i - 1]]) classes++;
            cn[p[i]] = classes - 1;
        }

        for (int h = 0; (1 << h) < n; h++) {
            for (int i = 0; i < n; i++) {
                pn[i] = p[i] - (1 << h);
                if (pn[i] < 0) pn[i] += n;
            }
            fill(c.begin(), c.begin() + classes, 0);
            for (int i = 0; i < n; i++) c[cn[pn[i]]]++;
            for (int i = 1; i < classes; i++) c[i] += c[i - 1];
            for (int i = n - 1; i >= 0; i--) p[--c[cn[pn[i]]]] = pn[i];

            cn_new[p[0]] = 0;
            classes = 1;
            for (int i = 1; i < n; i++) {
                pair<int, int> cur = {cn[p[i]], cn[(p[i] + (1 << h)) % n]};
                pair<int, int> prev = {cn[p[i - 1]], cn[(p[i - 1] + (1 << h)) % n]};
                if (cur != prev) classes++;
                cn_new[p[i]] = classes - 1;
            }
            cn.swap(cn_new); // Avoids heavy reallocation
            if (classes == n) break; 
        }
        sa = p;
        for(int i = 0; i < n; i++) rnk[sa[i]] = i;
    }

    void build_lcp() {
        int k = 0;
        lcp.assign(n, 0);
        for (int i = 0; i < n - 1; i++) { 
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
    cin >> s;
    int n = s.length();
    
    // O(N * 26) Build Next Occurrence Array
    for (int c = 0; c < 26; ++c) {
        nxt[n][c] = n; 
    }
    for (int i = n - 1; i >= 0; --i) {
        for (int c = 0; c < 26; ++c) {
            nxt[i][c] = nxt[i + 1][c];
        }
        nxt[i][s[i] - 'a'] = i;
    }

    SuffixArray sa(s);
    long long total = 0;

    // Process each suffix one by one
    for (int i = 1; i <= n; ++i) { 
        int idx = sa.sa[i];
        int lcp_val = sa.lcp[i];
        
        int P[27];
        int p_sz = 0;
        
        // Extract up to 26 distinct character positions
        for (int c = 0; c < 26; ++c) {
            if (nxt[idx][c] < n) {
                P[p_sz++] = nxt[idx][c];
            }
        }
        sort(P, P + p_sz);
        P[p_sz++] = n; // Upper bound
        
        // Match bounds to add sums in O(1)
        for (int r = 1; r < p_sz; ++r) {
            int L_start = P[r - 1] - idx + 1;
            int L_end = P[r] - idx;
            
            // Overlap exactly with the distinct substrings [lcp + 1, n - idx]
            int A = max(L_start, lcp_val + 1);
            int B = min(L_end, n - idx);
            
            if (A <= B) {
                long long sum = (pref[r][B] - pref[r][A - 1] + MOD) % MOD;
                total = (total + sum) % MOD;
            }
        }
    }
    
    cout << total << "\n";
}

int main() {
    // Esport-level Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    precompute();
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
