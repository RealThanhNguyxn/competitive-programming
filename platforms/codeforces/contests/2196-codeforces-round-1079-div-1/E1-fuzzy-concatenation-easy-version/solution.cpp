#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct SparseTable {
    int n = 0, r = 0;
    vector<vector<T>> t; // 1-indexed

    static inline T f(const T &x, const T &y){ return min(x, y); }

    void build(const vector<T> &a){
        n = (int)a.size();
        r = 32 - __builtin_clz(n);
        t.assign(r, vector<T>(n + 1));
        for(int i = 1; i <= n; i++) t[0][i] = a[i - 1];
        for(int k = 1; k < r; k++){
            for(int i = 1; i + (1 << k) - 1 <= n; i++){
                t[k][i] = f(t[k - 1][i], t[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    // l, rr: 1-indexed inclusive
    T query(int l, int rr){
        int k = 31 - __builtin_clz(rr - l + 1);
        return f(t[k][l], t[k][rr - (1 << k) + 1]);
    }
};

struct SuffixArray {
    int n = 0;          // length with extra sentinel
    vector<int> sa;     // size n
    vector<int> lcp;    // size n-1
    vector<int> s;      // original chars as ints, size n-1
    vector<int> inv_sa; // size n
    SparseTable<int> st_lcp;

    void build(const string &str){
        s.resize(str.size());
        for(size_t i = 0; i < str.size(); i++) s[i] = (unsigned char)str[i];
        _build(s);
        _build_lcp();
        st_lcp.build(lcp);
    }

    void _build(const vector<int> &a){
        vector<int> vals = a;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        int L = (int)a.size();
        n = L + 1;
        sa.resize(n);
        vector<int> c(n);

        for(int i = 0; i < L; i++){
            c[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
            sa[i] = i;
        }
        c[n - 1] = 0;
        sa[n - 1] = n - 1;

        for(int k = 1; (k >> 1) < n; k <<= 1){
            if(k != 1){
                int shift = k >> 1;
                for(int i = 0; i < n; i++){
                    sa[i] = (sa[i] - shift + n) % n;
                }
            }

            vector<int> cnt(n);
            for(int i = 0; i < n; i++) cnt[c[sa[i]]]++;
            int sum = 0;
            for(int i = 0; i < n; i++){
                int cur = cnt[i];
                cnt[i] = sum;
                sum += cur;
            }

            vector<int> new_sa(n);
            for(int i = 0; i < n; i++) new_sa[cnt[c[sa[i]]]++] = sa[i];
            sa.swap(new_sa);

            if(k != 1){
                vector<int> new_c(n);
                new_c[sa[0]] = 0;
                for(int i = 1; i < n; i++){
                    pair<int,int> prev = {c[sa[i - 1]], c[(sa[i - 1] + (k >> 1)) % n]};
                    pair<int,int> now  = {c[sa[i]],     c[(sa[i]     + (k >> 1)) % n]};
                    new_c[sa[i]] = new_c[sa[i - 1]] + (now != prev);
                }
                c.swap(new_c);
            }
        }
    }

    void _build_lcp(){
        lcp.assign(n - 1, 0);
        inv_sa.assign(n, 0);
        for(int i = 0; i < n; i++) inv_sa[sa[i]] = i;

        int k = 0;
        for(int i = 0; i < n; i++){
            int r = inv_sa[i];
            if(r == n - 1){
                k = 0;
                continue;
            }
            int j = sa[r + 1];
            while(i + k < n - 1 && j + k < n - 1 && s[i + k] == s[j + k]) k++;
            lcp[r] = k;
            if(k) k--;
        }
    }

    int get_lcp(int i, int j){
        if(i == j) return (n - 1 - i);
        int ri = inv_sa[i], rj = inv_sa[j];
        if(ri > rj) swap(ri, rj);
        // range [ri, rj-1] in lcp => query(ri+1, rj)
        return st_lcp.query(ri + 1, rj);
    }
};

void solve(){
    int n, m;
    cin >> n >> m;
    string s, t;
    cin >> s >> t;

    string all = s + "%" + t;      // build SA on this
    SuffixArray sa;
    sa.build(all);
    all.push_back('#');            // extra guard char for comparisons

    vector<int> from_s;
    from_s.reserve(n);
    for(int idx = 0; idx < n + m + 2; idx++){
        if(sa.sa[idx] < n) from_s.push_back(idx); // suffixes starting in s
    }

    auto compare_suff = [&](int start, int pos, char ch, int suff_num) -> pair<int,int> {
        // suff_num in [1..n], 0 and n+1 are sentinels for binary search
        if(suff_num == 0 || suff_num > n) return {1, 0};

        int rel = pos - start;        // position inside current segment
        suff_num--;
        int s_idx = sa.sa[from_s[suff_num]];
        int t_idx = n + 1 + start;

        int lcp1 = sa.get_lcp(s_idx, t_idx);

        if(lcp1 < rel){
            char c1 = all[s_idx + lcp1];
            char c2 = all[t_idx + lcp1];
            return (c1 < c2) ? make_pair(1, lcp1) : make_pair(-1, lcp1);
        }
        if(lcp1 > rel){
            char c1 = all[s_idx + rel];
            int len = rel;
            char c2;
            if(c1 != ch){
                c2 = ch;
            } else {
                len = lcp1;
                c1 = all[s_idx + lcp1];
                c2 = all[t_idx + lcp1];
            }
            return (c1 < c2) ? make_pair(1, len) : make_pair(-1, len);
        }

        // lcp1 == rel
        char c1 = all[s_idx + lcp1];
        char c2 = ch;
        if(c1 < c2) return {1, rel};
        if(c1 > c2) return {-1, rel};

        int lcp2 = sa.get_lcp(s_idx + lcp1 + 1, t_idx + lcp1 + 1);
        c1 = all[s_idx + lcp1 + 1 + lcp2];
        c2 = all[t_idx + lcp1 + 1 + lcp2];
        int total = rel + 1 + lcp2;
        return (c1 < c2) ? make_pair(1, total) : make_pair(-1, total);
    };

    auto get_max_len = [&](int start, int pos, char ch) -> int {
        int l = 0, r = (int)from_s.size();
        while(l <= r){
            int mid = l + (r - l) / 2;
            if(compare_suff(start, pos, ch, mid).first == -1) r = mid - 1;
            else l = mid + 1;
        }
        int res = 0;
        res = max(res, compare_suff(start, pos, ch, l - 1).second);
        res = max(res, compare_suff(start, pos, ch, l).second);
        return res;
    };

    int ans = 0;
    int start = 0;
    int pred = -1;

    for(int i = 0; i < m; i++){
        int mx_len = 0;
        for(char ch = 'a'; ch <= 'z'; ch++){
            mx_len = max(mx_len, get_max_len(start, i, ch));
        }
        pred = max(pred, mx_len);

        if(mx_len < i - start + 1){
            ans++;
            start += pred;
            pred = -1;
            i = start - 1;
        }
    }

    if(start != m) ans++;
    cout << ans << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while(T--) solve();
    return 0;
}