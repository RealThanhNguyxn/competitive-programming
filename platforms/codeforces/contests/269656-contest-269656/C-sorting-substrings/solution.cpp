#include <bits/stdc++.h>
using namespace std;

struct RMQ {
    int n;
    vector<int> lg;
    vector<vector<int>> st; // st[k][i] = min on [i, i+2^k-1]

    RMQ() : n(0) {}
    RMQ(const vector<int>& a) { build(a); }

    void build(const vector<int>& a) {
        n = (int)a.size();
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;

        int K = lg[n] + 1;
        st.assign(K, vector<int>(n));
        st[0] = a;
        for (int k = 1; k < K; k++) {
            int len = 1 << k;
            int half = len >> 1;
            for (int i = 0; i + len <= n; i++) {
                st[k][i] = min(st[k - 1][i], st[k - 1][i + half]);
            }
        }
    }

    int query(int l, int r) const { // inclusive
        if (l > r) return INT_MAX;
        int k = lg[r - l + 1];
        return min(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

static void counting_sort(vector<int>& sa, const vector<int>& rnk, int k, int maxRank) {
    int n = (int)sa.size();
    vector<int> tmp(n);
    vector<int> cnt(maxRank + 2, 0); // keys in [0..maxRank+1]

    auto key2 = [&](int i) -> int {
        int j = i + k;
        return (j < n) ? (rnk[j] + 1) : 0;
    };

    for (int i = 0; i < n; i++) cnt[key2(sa[i])]++;
    for (int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) {
        int x = sa[i];
        tmp[--cnt[key2(x)]] = x;
    }
    sa.swap(tmp);

    // now sort by first key
    vector<int> cnt1(maxRank + 2, 0);
    auto key1 = [&](int i) -> int { return rnk[i] + 1; };

    for (int i = 0; i < n; i++) cnt1[key1(sa[i])]++;
    for (int i = 1; i < (int)cnt1.size(); i++) cnt1[i] += cnt1[i - 1];
    for (int i = n - 1; i >= 0; i--) {
        int x = sa[i];
        tmp[--cnt1[key1(x)]] = x;
    }
    sa.swap(tmp);
}

static vector<int> build_sa(const string& s) {
    int n = (int)s.size();
    vector<int> sa(n), rnk(n), tmp(n);

    for (int i = 0; i < n; i++) sa[i] = i;

    // initial ranks: characters (33..127), but use unsigned char to be safe
    for (int i = 0; i < n; i++) rnk[i] = (int)(unsigned char)s[i];

    // compress ranks
    {
        vector<int> vals = rnk;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        for (int i = 0; i < n; i++) {
            rnk[i] = (int)(lower_bound(vals.begin(), vals.end(), rnk[i]) - vals.begin());
        }
    }

    int maxRank = *max_element(rnk.begin(), rnk.end());
    for (int k = 1; k < n; k <<= 1) {
        counting_sort(sa, rnk, k, maxRank);

        tmp[sa[0]] = 0;
        int classes = 1;

        auto get2 = [&](int i) -> int { return (i + k < n) ? rnk[i + k] : -1; };

        for (int i = 1; i < n; i++) {
            int a = sa[i - 1], b = sa[i];
            if (rnk[a] != rnk[b] || get2(a) != get2(b)) classes++;
            tmp[b] = classes - 1;
        }

        rnk.swap(tmp);
        maxRank = classes - 1;
        if (maxRank == n - 1) break;
    }

    return sa;
}

static vector<int> build_lcp(const string& s, const vector<int>& sa, vector<int>& inv) {
    int n = (int)s.size();
    inv.assign(n, 0);
    for (int i = 0; i < n; i++) inv[sa[i]] = i;

    vector<int> lcp(n, 0);
    int h = 0;
    for (int i = 0; i < n; i++) {
        int pos = inv[i];
        if (pos == 0) continue;
        int j = sa[pos - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[pos] = h; // lcp between sa[pos] and sa[pos-1]
        if (h) h--;
    }
    return lcp;
}

struct Sub {
    int l, r; // 1-indexed
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    getline(cin, s);
    while (s.size() == 0 && !cin.eof()) getline(cin, s);

    int n;
    cin >> n;
    vector<Sub> subs(n);
    for (int i = 0; i < n; i++) cin >> subs[i].l >> subs[i].r;

    int N = (int)s.size();
    auto sa = build_sa(s);
    vector<int> inv;
    auto lcp = build_lcp(s, sa, inv);
    RMQ rmq(lcp);

    auto lcp_suffix = [&](int i, int j) -> int {
        if (i == j) return N - i;
        int pi = inv[i], pj = inv[j];
        if (pi > pj) swap(pi, pj);
        // min on lcp[pi+1..pj]
        return rmq.query(pi + 1, pj);
    };

    auto cmp = [&](const Sub& A, const Sub& B) -> bool {
        int aL = A.l - 1, aR = A.r - 1;
        int bL = B.l - 1, bR = B.r - 1;
        int lenA = aR - aL + 1;
        int lenB = bR - bL + 1;

        int x = lcp_suffix(aL, bL);
        int mn = min(lenA, lenB);

        if (x >= mn) {
            if (lenA != lenB) return lenA < lenB;
            if (A.l != B.l) return A.l < B.l;
            return A.r < B.r;
        }
        unsigned char ca = (unsigned char)s[aL + x];
        unsigned char cb = (unsigned char)s[bL + x];
        if (ca != cb) return ca < cb;

        // Should not happen, but keep strict weak ordering safe:
        if (A.l != B.l) return A.l < B.l;
        return A.r < B.r;
    };

    sort(subs.begin(), subs.end(), cmp);

    for (auto &p : subs) {
        cout << p.l << ' ' << p.r << '\n';
    }
    return 0;
}
