#include <bits/stdc++.h>
using namespace std;

static vector<int> build_sa(string s) {
    // s already contains '$' as unique smallest char
    int n = (int)s.size();
    vector<int> p(n), c(n), pn(n), cn(n);

    // k = 0 (counting sort by char)
    const int ALPH = 256;
    vector<int> cnt(max(ALPH, n), 0);
    for (unsigned char ch : s) cnt[ch]++;
    for (int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
    for (int i = 0; i < n; i++) {
        unsigned char ch = (unsigned char)s[i];
        p[--cnt[ch]] = i;
    }

    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; i++) {
        if (s[p[i]] != s[p[i - 1]]) classes++;
        c[p[i]] = classes - 1;
    }

    vector<int> cntc;
    int k = 0;
    while ((1 << k) < n) {
        int shift = 1 << k;

        for (int i = 0; i < n; i++) {
            pn[i] = p[i] - shift;
            if (pn[i] < 0) pn[i] += n;
        }

        // counting sort by class
        cntc.assign(classes, 0);
        for (int x : pn) cntc[c[x]]++;
        for (int i = 1; i < classes; i++) cntc[i] += cntc[i - 1];
        for (int i = n - 1; i >= 0; i--) {
            int x = pn[i];
            p[--cntc[c[x]]] = x;
        }

        cn[p[0]] = 0;
        int classes_new = 1;
        for (int i = 1; i < n; i++) {
            pair<int,int> cur = {c[p[i]], c[(p[i] + shift) % n]};
            pair<int,int> prv = {c[p[i - 1]], c[(p[i - 1] + shift) % n]};
            if (cur != prv) classes_new++;
            cn[p[i]] = classes_new - 1;
        }
        c.swap(cn);
        classes = classes_new;
        k++;
    }
    return p; // SA of s (with '$')
}

static vector<int> build_lcp_kasai(const string &s, const vector<int> &sa) {
    int n = (int)s.size();
    vector<int> rank(n);
    for (int i = 0; i < n; i++) rank[sa[i]] = i;

    vector<int> lcp(n - 1, 0); // lcp[i] = LCP(sa[i], sa[i+1])
    int k = 0;
    for (int i = 0; i < n; i++) {
        int r = rank[i];
        if (r == n - 1) { k = 0; continue; }
        int j = sa[r + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        lcp[r] = k;
        if (k) k--;
    }
    return lcp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    string sd = s;
    sd.push_back('$');

    auto sa = build_sa(sd);
    auto lcp = build_lcp_kasai(sd, sa);

    long long total = 1LL * n * (n + 1) / 2;
    long long common = 0;

    // sa[0] is position n (the "$" suffix), ignore it
    // lcp[i] is between sa[i] and sa[i+1]
    // among real suffixes (indices 1..n in SA), subtract lcp[1..n-1]
    for (int i = 1; i <= n - 1; i++) common += lcp[i];

    cout << (total - common) << "\n";
    return 0;
}
