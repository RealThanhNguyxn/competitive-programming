#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    s.push_back('$');
    int n = (int)s.size();

    vector<int> p(n), c(n);

    // k = 0: sort by single character using counting sort
    {
        const int ALPH = 256;
        vector<int> cnt(max(ALPH, n), 0);
        for (char ch : s) cnt[(unsigned char)ch]++;
        for (int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
        for (int i = 0; i < n; i++) {
            p[--cnt[(unsigned char)s[i]]] = i;
        }

        c[p[0]] = 0;
        int classes = 1;
        for (int i = 1; i < n; i++) {
            if (s[p[i]] != s[p[i - 1]]) classes++;
            c[p[i]] = classes - 1;
        }

        int k = 0;
        vector<int> pn(n), cn(n);
        while ((1 << k) < n) {
            for (int i = 0; i < n; i++) {
                pn[i] = p[i] - (1 << k);
                if (pn[i] < 0) pn[i] += n;
            }

            // counting sort by class c
            vector<int> cntc(classes, 0);
            for (int x : pn) cntc[c[x]]++;
            for (int i = 1; i < classes; i++) cntc[i] += cntc[i - 1];
            for (int i = n - 1; i >= 0; i--) {
                int x = pn[i];
                p[--cntc[c[x]]] = x;
            }

            cn[p[0]] = 0;
            int classes_new = 1;
            for (int i = 1; i < n; i++) {
                pair<int,int> cur = {c[p[i]], c[(p[i] + (1 << k)) % n]};
                pair<int,int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << k)) % n]};
                if (cur != prev) classes_new++;
                cn[p[i]] = classes_new - 1;
            }
            c.swap(cn);
            classes = classes_new;
            k++;
        }
    }

    // print suffix array of s+'$' (size n)
    for (int i = 0; i < n; i++) {
        cout << p[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
