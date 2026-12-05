#include <bits/stdc++.h>
using namespace std;

static const int ALPH = 256;

static vector<int> build_suffix_array(string s) {
    s.push_back('$');
    int n = (int)s.size();

    vector<int> p(n), c(n), pn(n), cn(n);

    // k=0 sort by char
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
    return p; // size n, indices in (t+'$')
}

// compare suffix s[pos..] with pattern pat
// return -1 if suffix < pat, 0 if pat is prefix of suffix, 1 if suffix > pat
static inline int cmp_suffix_pat(const string &s, int pos, const string &pat) {
    int n = (int)s.size();
    int m = (int)pat.size();
    for (int i = 0; i < m; i++) {
        int j = pos + i;
        if (j >= n) return -1;           // suffix ended => smaller
        char a = s[j], b = pat[i];
        if (a < b) return -1;
        if (a > b) return 1;
    }
    return 0; // matched all pat chars
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t;
    cin >> t;

    vector<int> sa = build_suffix_array(t);
    string s = t;
    s.push_back('$'); // same string used in SA

    int q;
    cin >> q;
    while (q--) {
        string pat;
        cin >> pat;

        int l = 0, r = (int)sa.size();
        while (l < r) {
            int mid = (l + r) >> 1;
            int c = cmp_suffix_pat(s, sa[mid], pat);
            if (c < 0) l = mid + 1;
            else r = mid;
        }

        bool ok = (l < (int)sa.size() && cmp_suffix_pat(s, sa[l], pat) == 0);
        cout << (ok ? "Yes\n" : "No\n");
    }
    return 0;
}
