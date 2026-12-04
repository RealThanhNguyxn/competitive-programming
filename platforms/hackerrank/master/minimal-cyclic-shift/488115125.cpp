#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
const int G = 3;

int modPow(long long x, long long e) {
    long long r = 1;
    x %= MOD;
    while (e) {
        if (e & 1) r = r * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return (int)r;
}

void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modPow(G, (MOD - 1) / len);
        if (invert) wlen = modPow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j];
                int v = (int)(a[i + j + len / 2] * w % MOD);
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        long long nInv = modPow(n, MOD - 2);
        for (int& x : a) x = (int)(x * nInv % MOD);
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
    for (int i = 0; i < n; i++) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(need);
    return fa;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long k;
    if (!(cin >> n >> k)) return 0;
    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;

    if (k >= n - 1) {
        cout << 0 << "\n";
        return 0;
    }
    int r = (int)(k + 1);      // order of finite difference
    int L = n - r;             // number of equations

    // c_j = (-1)^(r-j) C(r, j); cr = reversed c.
    vector<long long> fact(r + 1), invFact(r + 1);
    fact[0] = 1;
    for (int i = 1; i <= r; i++) fact[i] = fact[i - 1] * i % MOD;
    invFact[r] = modPow(fact[r], MOD - 2);
    for (int i = r; i > 0; i--) invFact[i - 1] = invFact[i] * i % MOD;
    vector<int> cr(r + 1);
    for (int j = 0; j <= r; j++) {
        long long comb = fact[r] * invFact[j] % MOD * invFact[r - j] % MOD;
        int cj = (int)comb;
        if ((r - j) & 1) cj = (MOD - cj) % MOD;
        cr[r - j] = cj;
    }

    // A_i = sum_j c_j a_{i+j} = (a * cr)_{i+r}
    vector<int> convA = multiply(a, cr);
    vector<int> A(L);
    for (int i = 0; i < L; i++) A[i] = convA[i + r];

    // D_t = sum_j c_j b_{(t+j) mod n} = (b+b * cr)_{t+r}
    vector<int> b2(2 * n);
    for (int i = 0; i < 2 * n; i++) b2[i] = b[i % n];
    vector<int> convD = multiply(b2, cr);
    vector<int> D(n);
    for (int t = 0; t < n; t++) D[t] = convD[t + r];

    // KMP: find smallest x < n with D[x..x+L-1] == A (D read cyclically).
    vector<int> pi(L, 0);
    for (int i = 1; i < L; i++) {
        int j = pi[i - 1];
        while (j > 0 && A[i] != A[j]) j = pi[j - 1];
        if (A[i] == A[j]) j++;
        pi[i] = j;
    }
    int answer = -1;
    int j = 0;
    int textLen = n + L - 1;
    for (int i = 0; i < textLen; i++) {
        int cur = D[i % n];
        while (j > 0 && cur != A[j]) j = pi[j - 1];
        if (cur == A[j]) j++;
        if (j == L) {
            answer = i - L + 1;
            break;
        }
    }
    cout << answer << "\n";
    return 0;
}
