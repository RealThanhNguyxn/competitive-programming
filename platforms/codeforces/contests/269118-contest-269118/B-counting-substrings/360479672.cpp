#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1'000'000'007;
static const int ALPH = 256;

static vector<int> build_suffix_array(string s) {
    s.push_back('$');
    int n = (int)s.size();

    vector<int> p(n), c(n), pn(n), cn(n);

    // k=0: sort by char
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
    return p; // suffix array of (original + '$'), size n
}

// Lexicographic compare between suffix S[pos..] and pattern P.
// return -1 if suffix < P, 0 if suffix == P, +1 if suffix > P.
static inline int cmp_suffix_pattern_lex(const string &S, int pos, const string &P) {
    int n = (int)S.size();
    int m = (int)P.size();
    int i = 0;
    while (i < m && pos + i < n) {
        char a = S[pos + i], b = P[i];
        if (a < b) return -1;
        if (a > b) return 1;
        i++;
    }
    // one ended
    if (i == m) {
        // pattern ended first => suffix is >= pattern
        // if suffix also ended here => equal, else suffix > pattern
        return (pos + i == n) ? 0 : 1;
    } else {
        // suffix ended first (pos+i==n) but pattern still has chars
        return -1;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t;
    cin >> t;

    vector<int> sa = build_suffix_array(t);
    string S = t;
    S.push_back('$'); // the exact string we built SA on

    int q;
    cin >> q;
    while (q--) {
        string pat;
        cin >> pat;

        int nsa = (int)sa.size();

        // lower bound: first suffix >= pat
        int lo = 0, hi = nsa;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            int c = cmp_suffix_pattern_lex(S, sa[mid], pat);
            if (c < 0) lo = mid + 1;
            else hi = mid;
        }
        int L = lo;

        // upper bound: first suffix > pat
        lo = 0; hi = nsa;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            int c = cmp_suffix_pattern_lex(S, sa[mid], pat);
            if (c <= 0) lo = mid + 1;
            else hi = mid;
        }
        int R = lo;

        // But we need suffixes that have pat as prefix, not suffix > pat logic.
        // Using [L, R) from lexicographic bounds works exactly for "all strings equal to pat",
        // but our suffixes are longer. We must instead bound by prefix match.
        // Fix: compute L = first suffix >= pat, and R = first suffix >= pat' where pat' is pat with last char increment? doesn't exist generally.
        // Better: do R using comparator "suffix startsWith pat" by searching first suffix where suffix < pat is false, and first where suffix < pat_as_upper is false.
        // Easiest: find range by:
        //   L = first suffix where suffix >= pat (lex)
        //   R = first suffix where suffix >= pat + '{'??? Not correct.
        // So we do this: use two bounds on prefix compare:
        //   define cmpPrefix(suf, pat): compare only up to min(len(pat), len(suf)),
        //   treat "suf has prefix pat" as equal (0), else usual.
        // Then:
        //   L = first with cmpPrefix >= 0
        //   R = first with cmpPrefix > 0
        // Let's implement that properly below.

        auto cmp_prefix = [&](int pos)->int{
            int n = (int)S.size(), m = (int)pat.size();
            for (int i = 0; i < m; i++) {
                int j = pos + i;
                if (j >= n) return -1;          // suffix ended => smaller
                char a = S[j], b = pat[i];
                if (a < b) return -1;
                if (a > b) return 1;
            }
            return 0; // pat is prefix of suffix
        };

        // L: first suffix with cmp_prefix >= 0  (i.e., not smaller than pat in prefix sense)
        lo = 0; hi = nsa;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            int c = cmp_prefix(sa[mid]);
            if (c < 0) lo = mid + 1;
            else hi = mid;
        }
        L = lo;

        // R: first suffix with cmp_prefix > 0  (strictly greater in prefix sense)
        lo = 0; hi = nsa;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            int c = cmp_prefix(sa[mid]);
            if (c <= 0) lo = mid + 1;
            else hi = mid;
        }
        R = lo;

        cout << (R - L) << "\n";
    }

    return 0;
}
