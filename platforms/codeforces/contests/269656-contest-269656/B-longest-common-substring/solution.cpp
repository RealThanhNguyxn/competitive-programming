#include <bits/stdc++.h>
using namespace std;

static vector<int> build_sa_with_sentinel(const string &s) {
    // s must end with '$' which is the smallest character and appears once
    int n = (int)s.size();
    vector<int> p(n), c(n), pn(n), cn(n);

    // k = 0: sort by char (counting)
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
    return p;
}

static vector<int> build_lcp_kasai(const string &s, const vector<int> &sa) {
    int n = (int)s.size();
    vector<int> rank(n);
    for (int i = 0; i < n; i++) rank[sa[i]] = i;

    vector<int> lcp(n - 1);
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

    string s, t;
    cin >> s >> t;

    int nS = (int)s.size();
    string u = s + '{' + t + '$';          // '{' delimiter, '$' sentinel
    int n = (int)u.size();
    int delim = nS;                        // position of '{'
    int dollar = n - 1;                    // position of '$'

    auto sa = build_sa_with_sentinel(u);
    auto lcp = build_lcp_kasai(u, sa);

    auto group = [&](int pos) -> int {
        if (pos < nS) return 0;                          // in s
        if (pos > delim && pos < dollar) return 1;       // in t
        return -1;                                       // '{' or '$'
    };

    int bestL = 0;
    for (int i = 0; i < n - 1; i++) {
        int g1 = group(sa[i]);
        int g2 = group(sa[i + 1]);
        if (g1 != -1 && g2 != -1 && g1 != g2) {
            bestL = max(bestL, lcp[i]);
        }
    }

    if (bestL == 0) {
        cout << "\n";
        return 0;
    }

    int ansPos = -1;

    // scan segments where adjacent lcp >= bestL
    int i = 0;
    while (i < n) {
        int j = i;
        bool hasS = false, hasT = false;

        auto add = [&](int pos) {
            int g = group(pos);
            if (g == 0) hasS = true;
            else if (g == 1) hasT = true;
        };

        add(sa[j]);
        while (j < n - 1 && lcp[j] >= bestL) {
            j++;
            add(sa[j]);
        }

        if (hasS && hasT) {
            // First suffix in this segment gives lexicographically minimal substring
            ansPos = sa[i];
            // (safe-guard) if somehow it's delimiter/$, move forward inside segment
            while (ansPos != -1 && group(ansPos) == -1 && i <= j) {
                i++;
                if (i <= j) ansPos = sa[i];
            }
            break;
        }

        i = j + 1;
    }

    cout << u.substr(ansPos, bestL) << "\n";
    return 0;
}
