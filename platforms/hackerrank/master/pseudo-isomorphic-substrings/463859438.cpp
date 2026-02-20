#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Switch to unsigned long long to utilize native CPU overflow instead of slow Modulo
using ull = unsigned long long;

const int MAXN = 100005;
const ull BASE1 = 100003;
const ull BASE2 = 13331;

ull P1[MAXN], P2[MAXN];
ull H1[MAXN], H2[MAXN];

int actual_D[MAXN];
int next_occ[MAXN][26];
int sorted_next[MAXN][26];
int sorted_next_sz[MAXN];
string R;
int N;

inline int get_D(int p, int i) {
    int idx = p + i;
    if (idx == next_occ[p][R[idx] - 'a']) return 0;
    return actual_D[idx];
}

int naive_lcp(int p1, int p2, int limit) {
    for (int i = 0; i < limit; ++i) {
        if (get_D(p1, i) != get_D(p2, i)) return i;
    }
    return limit;
}

// O(26) Hash evaluation - now blindingly fast with no modulo operations
inline pair<ull, ull> get_hash(int p, int L) {
    ull h1 = H1[p + L] - H1[p] * P1[L];
    ull h2 = H2[p + L] - H2[p] * P2[L];
    
    int sz = sorted_next_sz[p];
    for (int i = 0; i < sz; ++i) {
        int idx = sorted_next[p][i];
        if (idx >= p + L) break; 
        
        ull val = actual_D[idx];
        h1 -= val * P1[p + L - 1 - idx];
        h2 -= val * P2[p + L - 1 - idx];
    }
    
    return {h1, h2};
}

int get_lcp(int p1, int p2) {
    if (p1 == p2) return N - p1;
    int max_len = min(N - p1, N - p2);
    
    int limit = min(max_len, 20); // Naive check for short lengths
    int nl = naive_lcp(p1, p2, limit);
    if (nl < limit) return nl;
    if (limit == max_len) return max_len;
    
    int low = limit + 1, high = max_len, ans = limit;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (get_hash(p1, mid) == get_hash(p2, mid)) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

bool compare_suffixes(int p1, int p2) {
    if (p1 == p2) return false;
    int lcp = get_lcp(p1, p2);
    if (lcp == N - p1) return true; 
    if (lcp == N - p2) return false; 
    return get_D(p1, lcp) < get_D(p2, lcp);
}

void precompute() {
    P1[0] = 1; P2[0] = 1;
    for (int i = 1; i <= N; ++i) {
        P1[i] = P1[i - 1] * BASE1;
        P2[i] = P2[i - 1] * BASE2;
    }
    
    H1[0] = 0; H2[0] = 0;
    for (int i = 0; i < N; ++i) {
        H1[i + 1] = H1[i] * BASE1 + actual_D[i];
        H2[i + 1] = H2[i] * BASE2 + actual_D[i];
    }
}

int main() {
    // Esport-level Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    string S;
    if (!(cin >> S)) return 0;
    
    N = S.length();
    R = S;
    reverse(R.begin(), R.end()); 
    
    vector<int> last_seen(26, -1);
    vector<int> prev_occ(N, -1);
    
    for (int i = 0; i < N; ++i) {
        int c = R[i] - 'a';
        prev_occ[i] = last_seen[c];
        last_seen[c] = i;
        if (prev_occ[i] != -1) {
            actual_D[i] = i - prev_occ[i];
        } else {
            actual_D[i] = 0;
        }
    }
    
    for (int c = 0; c < 26; ++c) {
        next_occ[N][c] = N;
    }
    for (int i = N - 1; i >= 0; --i) {
        for (int c = 0; c < 26; ++c) {
            next_occ[i][c] = next_occ[i + 1][c];
        }
        next_occ[i][R[i] - 'a'] = i;
    }
    
    for (int p = 0; p < N; ++p) {
        int sz = 0;
        for (int c = 0; c < 26; ++c) {
            if (next_occ[p][c] < N) {
                sorted_next[p][sz++] = next_occ[p][c];
            }
        }
        sort(sorted_next[p], sorted_next[p] + sz);
        sorted_next_sz[p] = sz;
    }
    
    precompute();
    
    vector<int> sa(N);
    for (int i = 0; i < N; ++i) sa[i] = i;
    sort(sa.begin(), sa.end(), compare_suffixes);
    
    vector<int> rank_sa(N);
    for (int i = 0; i < N; ++i) {
        rank_sa[sa[i]] = i;
    }
    
    vector<long long> final_ans(N);
    long long current_total = 0;
    
    // O(N) Array-based Doubly Linked List setup
    vector<int> prev_node(N), next_node(N);
    for (int i = 0; i < N; ++i) {
        prev_node[i] = i - 1;
        next_node[i] = i + 1;
        current_total += (N - sa[i]);
        if (i > 0) {
            current_total -= get_lcp(sa[i], sa[i - 1]);
        }
    }
    
    final_ans[N - 1] = current_total;
    
    // Process backwards: Removing suffixes in O(1) time using the linked list
    for (int p = 0; p < N - 1; ++p) {
        int r = rank_sa[p];
        int left_r = prev_node[r];
        int right_r = next_node[r];
        
        current_total -= (N - p);
        
        if (left_r >= 0) {
            current_total += get_lcp(p, sa[left_r]);
            next_node[left_r] = right_r;
        }
        if (right_r < N) {
            current_total += get_lcp(p, sa[right_r]);
            prev_node[right_r] = left_r;
        }
        if (left_r >= 0 && right_r < N) {
            current_total -= get_lcp(sa[left_r], sa[right_r]);
        }
        
        final_ans[N - 2 - p] = current_total;
    }
    
    for (int i = 0; i < N; ++i) {
        cout << final_ans[i] << "\n";
    }
    
    return 0;
}
