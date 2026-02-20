#include <bits/stdc++.h>
using namespace std;

using u64  = unsigned long long;
using u128 = __uint128_t;

constexpr u64 MOD  = (1ULL << 61) - 1;
constexpr u64 BASE = 131;
constexpr int MAXN = 400005;
u64 pw[MAXN];

u64 mod_m(u128 a) {
    u64 hi = a >> 61, lo = a & MOD;
    u64 r = hi + lo;
    return r >= MOD ? r - MOD : r;
}
u64 mul(u64 a, u64 b) { return mod_m((u128)a * b); }
u64 add(u64 a, u64 b) { a += b; return a >= MOD ? a - MOD : a; }
u64 sub(u64 a, u64 b) { return add(a, MOD - b); }

void precompute() {
    pw[0] = 1;
    for (int i = 1; i < MAXN; i++) pw[i] = mul(pw[i-1], BASE);
}

struct Hash {
    vector<u64> h;
    void build(const string& s) {
        int n = s.size();
        h.assign(n + 1, 0);
        for (int i = 0; i < n; i++)
            h[i+1] = add(mul(h[i], BASE), s[i]);
    }
    // hash of s[l..r)
    u64 get(int l, int r) const {
        return sub(h[r], mul(h[l], pw[r - l]));
    }
};

// Hash of first k chars of s1[i1:] ++ s2[i2:]
u64 cat(const Hash& h1, int i1, int n1,
        const Hash& h2, int i2, int /*n2*/, int k) {
    int take1 = min(k, n1 - i1);
    if (take1 == k) return h1.get(i1, i1 + k);
    int take2 = k - take1;
    return add(mul(h1.get(i1, n1), pw[take2]), h2.get(i2, i2 + take2));
}

string solve(const string& a, const string& b) {
    int la = a.size(), lb = b.size();
    Hash ha, hb;
    ha.build(a); hb.build(b);

    string res;
    res.reserve(la + lb);
    int i = 0, j = 0;

    while (i < la && j < lb) {
        int na = la - i, nb = lb - j, total = na + nb;

        // Binary search: LCP of (a[i:]++b[j:]) vs (b[j:]++a[i:])
        int lo = 0, hi = total;
        while (lo < hi) {
            int mid = (lo + hi + 1) >> 1;
            u64 hab = cat(ha, i, la, hb, j, lb, mid);
            u64 hba = cat(hb, j, lb, ha, i, la, mid);
            if (hab == hba) lo = mid; else hi = mid - 1;
        }

        // First differing character in each concatenation
        char ca = (lo < na) ? a[i + lo] : b[j + lo - na];
        char cb = (lo < nb) ? b[j + lo] : a[i + lo - nb];

        if (ca <= cb) res += a[i++];
        else          res += b[j++];
    }

    res.append(a, i, string::npos);
    res.append(b, j, string::npos);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    precompute();

    int t; cin >> t;
    while (t--) {
        string a, b;
        cin >> a >> b;
        cout << solve(a, b) << '\n';
    }
}
