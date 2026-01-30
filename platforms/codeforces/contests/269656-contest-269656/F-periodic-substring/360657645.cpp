#include <bits/stdc++.h>
using namespace std;

static vector<int> build_sa(const string& s) {
    int n = (int)s.size();
    vector<int> sa(n), rnk(n), tmp(n), tmp_sa(n);

    for (int i = 0; i < n; i++) {
        sa[i] = i;
        rnk[i] = s[i] - 'a';
    }

    vector<int> cnt(max(n, 30) + 2);

    auto radix_sort = [&](int k, int maxRank) {
        int K = maxRank + 2;

        // sort by second key
        fill(cnt.begin(), cnt.begin() + K, 0);
        for (int i = 0; i < n; i++) {
            int j = sa[i] + k;
            int key = (j < n) ? (rnk[j] + 1) : 0;
            cnt[key]++;
        }
        for (int i = 1; i < K; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) {
            int x = sa[i];
            int j = x + k;
            int key = (j < n) ? (rnk[j] + 1) : 0;
            tmp_sa[--cnt[key]] = x;
        }
        sa.swap(tmp_sa);

        // sort by first key
        fill(cnt.begin(), cnt.begin() + K, 0);
        for (int i = 0; i < n; i++) {
            int key = rnk[sa[i]] + 1;
            cnt[key]++;
        }
        for (int i = 1; i < K; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) {
            int x = sa[i];
            int key = rnk[x] + 1;
            tmp_sa[--cnt[key]] = x;
        }
        sa.swap(tmp_sa);
    };

    int maxRank = 25;
    for (int k = 1; k < n; k <<= 1) {
        radix_sort(k, maxRank);

        tmp[sa[0]] = 0;
        int classes = 1;

        auto r2 = [&](int i) -> int { return (i + k < n) ? rnk[i + k] : -1; };

        for (int i = 1; i < n; i++) {
            int a = sa[i - 1], b = sa[i];
            if (rnk[a] != rnk[b] || r2(a) != r2(b)) classes++;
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

    vector<int> lcp(n, 0); // lcp[i] = LCP(sa[i], sa[i-1]), lcp[0]=0
    int h = 0;
    for (int i = 0; i < n; i++) {
        int p = inv[i];
        if (p == 0) continue;
        int j = sa[p - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[p] = h;
        if (h) h--;
    }
    return lcp;
}

struct DSU {
    static const int INF = 1e9;
    vector<int> p, sz, mind;
    vector< set<int> > st;

    DSU(int n, const vector<int>& sa) : p(n), sz(n, 1), mind(n, INF), st(n) {
        iota(p.begin(), p.end(), 0);
        for (int i = 0; i < n; i++) st[i].insert(sa[i]);
    }

    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }

    // merge b into a (a is bigger)
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);

        mind[a] = min(mind[a], mind[b]);

        // small-to-large set merge, update min distance by neighbors
        for (int x : st[b]) {
            auto it = st[a].lower_bound(x);
            if (it != st[a].end()) mind[a] = min(mind[a], *it - x);
            if (it != st[a].begin()) {
                auto it2 = prev(it);
                mind[a] = min(mind[a], x - *it2);
            }
            st[a].insert(x);
        }
        st[b].clear();

        p[b] = a;
        sz[a] += sz[b];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();
    if (n == 1) {
        cout << 1 << "\n";
        return 0;
    }

    vector<int> sa = build_sa(s);
    vector<int> inv;
    vector<int> lcp = build_lcp(s, sa, inv);

    vector<pair<int,int>> edges;
    edges.reserve(n - 1);
    for (int i = 1; i < n; i++) edges.push_back({lcp[i], i}); // edge between i-1 and i in SA
    sort(edges.begin(), edges.end(), [&](auto &A, auto &B){
        return A.first > B.first;
    });

    DSU dsu(n, sa);
    int best = 1;

    for (auto [w, i] : edges) {
        if (w == 0) break;
        int a = dsu.find(i - 1);
        int b = dsu.find(i);
        if (a == b) continue;

        dsu.unite(a, b);
        int r = dsu.find(a);
        if (dsu.mind[r] != DSU::INF) {
            best = max(best, w / dsu.mind[r] + 1);
        }
    }

    cout << best << "\n";
    return 0;
}
