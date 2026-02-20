#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const long long INF = 1e18; // Safe bounds for large cost accumulations

// Suffix Array + LCP + O(1) RMQ
struct SuffixArray {
    string S;
    int n; // This will store the length INCLUDING the '$'
    vector<int> sa, rank, lcp;
    vector<vector<int>> rmq_lcp, rmq_sa;
    vector<int> log2_table;

    SuffixArray(const string& s) {
        S = s + '$'; // THE FIX: Append sentinel character to break cyclic shifts
        n = S.length();
        sa.resize(n); rank.resize(n); lcp.resize(n);
        build_sa(); build_lcp(); build_rmq();
    }

    void build_sa() {
        int max_alpha = 256; // Covers '$' perfectly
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
            if (classes == n) break; // Array fully sorted
        }
        sa = p; 
        for(int i = 0; i < n; i++) rank[sa[i]] = i;
    }

    void build_lcp() {
        int k = 0;
        for (int i = 0; i < n; i++) {
            int pi = rank[i];
            if (pi == 0) { k = 0; continue; }
            int j = sa[pi - 1];
            while (i + k < n && j + k < n && S[i + k] == S[j + k]) k++;
            lcp[pi - 1] = k;
            if (k > 0) k--;
        }
    }

    void build_rmq() {
        log2_table.resize(n + 1);
        log2_table[1] = 0;
        for (int i = 2; i <= n; i++) log2_table[i] = log2_table[i / 2] + 1;

        int logn = log2_table[n] + 1;
        rmq_lcp.assign(logn, vector<int>(n));
        rmq_sa.assign(logn, vector<int>(n));

        for (int i = 0; i < n; i++) {
            rmq_lcp[0][i] = lcp[i];
            rmq_sa[0][i] = sa[i];
        }

        for (int j = 1; j < logn; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                rmq_lcp[j][i] = min(rmq_lcp[j - 1][i], rmq_lcp[j - 1][i + (1 << (j - 1))]);
                rmq_sa[j][i] = min(rmq_sa[j - 1][i], rmq_sa[j - 1][i + (1 << (j - 1))]);
            }
        }
    }

    int get_lcp(int a, int b) { 
        if (a == b) return n - 1 - sa[a]; // Max valid match is until the '$'
        if (a > b) swap(a, b);
        b--; 
        int len = b - a + 1;
        int k = log2_table[len];
        return min(rmq_lcp[k][a], rmq_lcp[k][b - (1 << k) + 1]);
    }

    int get_min_sa(int L, int R) {
        int len = R - L + 1;
        int k = log2_table[len];
        return min(rmq_sa[k][L], rmq_sa[k][R - (1 << k) + 1]);
    }
    
    bool check(int i, int k) {
        int rank_i = rank[i];
        
        int low = 0, high = rank_i, L = rank_i;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (get_lcp(mid, rank_i) >= k) {
                L = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        
        low = rank_i, high = n - 1;
        int R = rank_i;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (get_lcp(rank_i, mid) >= k) {
                R = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        
        int min_pos = get_min_sa(L, R);
        return min_pos <= i - k;
    }
};

void solve() {
    int original_n;
    long long A, B;
    if (!(cin >> original_n >> A >> B)) return;
    string s;
    cin >> s;
    
    SuffixArray sa(s);
    vector<long long> dp(original_n + 1, INF);
    dp[0] = 0;

    int N_tree = original_n + 1;
    vector<long long> tree(2 * N_tree, INF);

    auto update_range = [&](int l, int r, long long val) {
        for (l += N_tree, r += N_tree; l < r; l >>= 1, r >>= 1) {
            if (l & 1) { tree[l] = min(tree[l], val); l++; }
            if (r & 1) { r--; tree[r] = min(tree[r], val); }
        }
    };

    auto query_point = [&](int p) {
        long long res = INF;
        for (p += N_tree; p > 0; p >>= 1) {
            res = min(res, tree[p]);
        }
        return res;
    };

    for (int i = 0; i < original_n; i++) {
        // Finalize dp[i] from any pending segment tree updates
        dp[i] = min(dp[i], query_point(i));
        
        // Option 1: Append single character 
        dp[i + 1] = min(dp[i + 1], dp[i] + A);
        
        // Option 2: Binary search max length K we can copy
        int K = 0;
        int low = 1, high = min(i, original_n - i);
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (sa.check(i, mid)) {
                K = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        
        // Safely update all reachable states dp[i+1...i+K] 
        if (K > 0) {
            update_range(i + 1, i + K + 1, dp[i] + B);
        }
    }
    
    dp[original_n] = min(dp[original_n], query_point(original_n));
    cout << dp[original_n] << "\n";
}

int main() {
    // Fast I/O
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
