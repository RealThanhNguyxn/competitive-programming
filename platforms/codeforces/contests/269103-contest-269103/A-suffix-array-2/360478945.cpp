#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    s.push_back('$');
    int n = (int)s.size();

    vector<int> p(n), c(n), pn(n), cn(n);

    // k = 0: sort by char (alphabet is small: '$' + 'a'..'z')
    {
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

            // counting sort by class c[pn[i]]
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
                int cur1 = c[p[i]];
                int cur2 = c[(p[i] + shift) % n];
                int prv1 = c[p[i - 1]];
                int prv2 = c[(p[i - 1] + shift) % n];
                if (cur1 != prv1 || cur2 != prv2) classes_new++;
                cn[p[i]] = classes_new - 1;
            }
            c.swap(cn);
            classes = classes_new;
            k++;
        }
    }

    for (int i = 0; i < n; i++) {
        cout << p[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
