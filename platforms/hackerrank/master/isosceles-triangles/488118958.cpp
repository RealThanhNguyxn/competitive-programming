#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

const int MOD = 998244353;
const int G = 3;

int modpow(int a, int e) {
    int64 r = 1, x = a;
    while (e) {
        if (e & 1) r = r * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return (int)r;
}

void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    static vector<int> rev;
    static vector<int> roots{0, 1};
    if ((int)rev.size() != n) {
        int k = __builtin_ctz(n);
        rev.assign(n, 0);
        for (int i = 0; i < n; i++) rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
    }
    if ((int)roots.size() < n) {
        int k = __builtin_ctz(roots.size());
        roots.resize(n);
        while ((1 << k) < n) {
            int z = modpow(G, (MOD - 1) >> (k + 1));
            for (int i = 1 << (k - 1); i < (1 << k); i++) {
                roots[2 * i] = roots[i];
                roots[2 * i + 1] = (int)((int64)roots[i] * z % MOD);
            }
            k++;
        }
    }
    for (int i = 0; i < n; i++)
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                int u = a[i + j];
                int v = (int)((int64)a[i + j + len] * roots[len + j] % MOD);
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + len] = u - v >= 0 ? u - v : u - v + MOD;
            }
        }
    }
    if (invert) {
        reverse(a.begin() + 1, a.end());
        int inv_n = modpow(n, MOD - 2);
        for (int& x : a) x = (int)((int64)x * inv_n % MOD);
    }
}

vector<int> multiply(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n);
    fb.resize(n);
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = (int)((int64)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(need);
    return fa;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; tc++) {
        string s;
        cin >> s;
        int n = (int)s.size();
        vector<int> x(n);
        int64 k0 = 0;
        for (int i = 0; i < n; i++) {
            x[i] = (s[i] == '0') ? 1 : 0;
            k0 += x[i];
        }
        // Cyclic convolution g = x * x (for color 0).
        vector<int> glin = multiply(x, x);
        vector<int64> gcyc(n);
        for (int i = 0; i < n; i++) {
            int64 v = glin[i];
            if (i + n < (int)glin.size()) v += glin[i + n];
            gcyc[i] = v;
        }
        int64 S0 = 0;
        int64 sumG = 0;
        for (int a = 0; a < n; a++) {
            int idx = (2 * a) % n;
            sumG += gcyc[idx];
            if (x[a]) S0 += gcyc[idx];
        }
        int64 k1 = n - k0;
        int64 S1 = (int64)(n - k0) * (n - 2 * k0) + (sumG - S0);
        int64 P0 = 0, P1 = 0;
        if (n % 2 == 0) {
            for (int a = 0; a < n; a++) {
                if (x[a] && x[a + n / 2 < n ? a + n / 2 : a - n / 2]) P0++;
                if (!x[a] && !x[a + n / 2 < n ? a + n / 2 : a - n / 2]) P1++;
            }
        }
        int64 A0 = (S0 - k0 - P0) / 2;
        int64 A1 = (S1 - k1 - P1) / 2;
        int64 ans = A0 + A1;
        if (n % 3 == 0) {
            int64 E = 0;
            int t = n / 3;
            for (int i = 0; i < t; i++) {
                if (s[i] == s[i + t] && s[i] == s[i + 2 * t]) E++;
            }
            ans -= 2 * E;
        }
        cout << "Case " << tc << ": " << ans << "\n";
    }
    return 0;
}
