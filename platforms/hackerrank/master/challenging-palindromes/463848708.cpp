#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Manacher's Algorithm: Lấy chiều dài chuỗi đối xứng lớn nhất bắt đầu tại mỗi vị trí
vector<int> get_max_pal_start(const string& S) {
    int n = S.length();
    if (n == 0) return {};
    string M = "^#";
    for (char c : S) { M += c; M += '#'; }
    M += "$";
    
    int m = M.length(), C = 0, R = 0;
    vector<int> P(m, 0);
    for (int i = 1; i < m - 1; i++) {
        int i_mirror = 2 * C - i;
        if (R > i) P[i] = min(R - i, P[i_mirror]);
        while (M[i + 1 + P[i]] == M[i - 1 - P[i]]) P[i]++;
        if (i + P[i] > R) { C = i; R = i + P[i]; }
    }
    
    vector<int> pal_start(n, 1);
    for (int i = 1; i < m - 1; i++) {
        if (P[i] == 0) continue;
        int start = (i - P[i] - 1) / 2;
        if (start >= 0 && start < n) {
            pal_start[start] = max(pal_start[start], P[i]);
        }
    }
    for (int i = 1; i < n; i++) {
        pal_start[i] = max(pal_start[i], pal_start[i - 1] - 2);
    }
    return pal_start;
}

// O(N log N) Suffix Array + LCP + RMQ
struct SuffixArray {
    string S;
    int n;
    vector<int> sa, rank, lcp;
    vector<vector<int>> rmq;

    SuffixArray(const string& s) : S(s), n(s.length()) {
        sa.resize(n); rank.resize(n); lcp.resize(n);
        build_sa(); build_lcp(); build_rmq();
    }

    void build_sa() {
        int max_alpha = 128;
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
            if (classes == n) break; // Thoát sớm nếu mảng đã được sort hoàn tất
        }
        sa = p; rank = cn;
    }

    void build_lcp() {
        int k = 0;
        for (int i = 0; i < n; i++) {
            int pi = rank[i];
            if (pi == 0) { k = 0; continue; }
            int j = sa[pi - 1];
            while (i + k < n && j + k < n && S[i + k] == S[j + k]) k++;
            lcp[pi] = k;
            if (k > 0) k--;
        }
    }

    void build_rmq() {
        int logn = 32 - __builtin_clz(n);
        rmq.assign(logn, vector<int>(n));
        for (int i = 0; i < n; i++) rmq[0][i] = lcp[i];
        for (int j = 1; j < logn; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                rmq[j][i] = min(rmq[j - 1][i], rmq[j - 1][i + (1 << (j - 1))]);
            }
        }
    }

    int get_lcp(int i, int j) {
        if (i == j) return n - i;
        int r1 = rank[i], r2 = rank[j];
        if (r1 > r2) swap(r1, r2);
        r1++;
        int len = r2 - r1 + 1;
        int log_len = 31 - __builtin_clz(len);
        return min(rmq[log_len][r1], rmq[log_len][r2 - (1 << log_len) + 1]);
    }
};

struct Candidate {
    int p1, len1, p2, len2;
};

// Truy vấn O(1) LCP của hai chuỗi được ghép (mỗi chuỗi gồm 2 segment)
int get_lcp_concat(int p1_a, int len1_a, int p2_a, int len2_a, 
                   int p1_b, int len1_b, int p2_b, int len2_b, SuffixArray& sa) {
    int lcp = sa.get_lcp(p1_a, p1_b);
    int m = min({lcp, len1_a, len1_b});
    if (m < len1_a && m < len1_b) return m;
    if (m == len1_a && m == len1_b) return m + min({sa.get_lcp(p2_a, p2_b), len2_a, len2_b});
    
    if (m == len1_a) {
        int lcp2 = sa.get_lcp(p2_a, p1_b + m);
        int m2 = min({lcp2, len2_a, len1_b - m});
        if (m2 < len2_a && m2 < len1_b - m) return m + m2;
        if (m2 == len1_b - m) return m + m2 + min({sa.get_lcp(p2_a + m2, p2_b), len2_a - m2, len2_b});
        return m + m2;
    } else {
        int lcp2 = sa.get_lcp(p1_a + m, p2_b);
        int m2 = min({lcp2, len1_a - m, len2_b});
        if (m2 < len1_a - m && m2 < len2_b) return m + m2;
        if (m2 == len1_a - m) return m + m2 + min({sa.get_lcp(p2_a, p2_b + m2), len2_a, len2_b - m2});
        return m + m2;
    }
}

void solve() {
    string A, B;
    cin >> A >> B;
    
    int N_a = A.length(), N_b = B.length();
    string rev_A = A; reverse(rev_A.begin(), rev_A.end());
    string rev_B = B; reverse(rev_B.begin(), rev_B.end());
    
    string T = A + "#" + B + "$" + rev_A + "%" + rev_B + "&";
    SuffixArray sa(T);
    
    int offset_A = 0, offset_B = N_a + 1;
    int offset_A_prime = N_a + N_b + 2, offset_B_prime = 2 * N_a + N_b + 3;

    auto get_type = [&](int pos) {
        if (pos >= offset_A && pos < offset_A + N_a) return 1;
        if (pos >= offset_B_prime && pos < offset_B_prime + N_b) return 2;
        return 0;
    };

    vector<int> L_A(N_a, 0), L_B(N_b, 0);

    auto compute_L = [&](int type_target, int type_source, vector<int>& L_target, int offset_target) {
        int last_source = -1, current_lcp = 0;
        for (int i = 0; i < (int)T.length(); i++) {
            if (i > 0 && last_source != -1) current_lcp = min(current_lcp, sa.lcp[i]);
            int t = get_type(sa.sa[i]);
            if (t == type_source) { last_source = i; current_lcp = 1e9; }
            else if (t == type_target && last_source != -1) {
                L_target[sa.sa[i] - offset_target] = max(L_target[sa.sa[i] - offset_target], current_lcp);
            }
        }
        last_source = -1; current_lcp = 0;
        for (int i = (int)T.length() - 1; i >= 0; i--) {
            int t = get_type(sa.sa[i]);
            if (t == type_source) { last_source = i; current_lcp = 1e9; }
            else if (t == type_target && last_source != -1) {
                L_target[sa.sa[i] - offset_target] = max(L_target[sa.sa[i] - offset_target], current_lcp);
            }
            if (i > 0 && last_source != -1) current_lcp = min(current_lcp, sa.lcp[i]);
        }
    };

    compute_L(1, 2, L_A, offset_A);
    compute_L(2, 1, L_B, offset_B_prime);

    vector<int> pal_A = get_max_pal_start(A);
    vector<int> pal_B_prime = get_max_pal_start(rev_B);
    vector<Candidate> cands;

    for (int i = 0; i < N_a; i++) {
        int L = L_A[i];
        if (L == 0) continue;
        int P = (i + L < N_a) ? pal_A[i + L] : 0;
        cands.push_back({offset_A + i, L + P, offset_A_prime + N_a - i - L, L});
    }

    for (int i = 0; i < N_b; i++) {
        int L = L_B[i];
        if (L == 0) continue;
        int P = (i + L < N_b) ? pal_B_prime[i + L] : 0;
        cands.push_back({offset_B_prime + i, L + P, offset_B + N_b - i - L, L});
    }

    Candidate best_cand;
    int best_len = -1;

    auto is_better = [&](const Candidate& c1, const Candidate& c2) {
        int lcp = get_lcp_concat(c1.p1, c1.len1, c1.p2, c1.len2, c2.p1, c2.len1, c2.p2, c2.len2, sa);
        int total_len = c1.len1 + c1.len2;
        if (lcp == total_len) return false;
        char ch1 = (lcp < c1.len1) ? T[c1.p1 + lcp] : T[c1.p2 + lcp - c1.len1];
        char ch2 = (lcp < c2.len1) ? T[c2.p1 + lcp] : T[c2.p2 + lcp - c2.len1];
        return ch1 < ch2;
    };

    for (const auto& c : cands) {
        int len = c.len1 + c.len2;
        if (best_len == -1 || len > best_len) {
            best_cand = c;
            best_len = len;
        } else if (len == best_len) {
            if (is_better(c, best_cand)) {
                best_cand = c;
            }
        }
    }

    if (best_len == -1) {
        cout << "-1\n";
    } else {
        cout << T.substr(best_cand.p1, best_cand.len1) << T.substr(best_cand.p2, best_cand.len2) << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    if (cin >> t) {
        while (t--) solve();
    }
    return 0;
}
