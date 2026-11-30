#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    char buf[BUFSIZE];
    inline char readChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    template <class T>
    bool readInt(T &out) {
        char c;
        do {
            c = readChar();
            if (!c) return false;
        } while (c <= ' ');
        bool neg = false;
        if (c == '-') { neg = true; c = readChar(); }
        unsigned long long val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = readChar();
        }
        out = neg ? (T)(-(long long)val) : (T)val;
        return true;
    }
};

static inline long long modInv(long long a, long long mod) {
    long long b = mod, u = 1, v = 0;
    while (b) {
        long long t = a / b;
        a -= t * b; swap(a, b);
        u -= t * v; swap(u, v);
    }
    // a is gcd, should be 1
    u %= mod;
    if (u < 0) u += mod;
    return u;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastScanner fs;
    int t;
    if (!fs.readInt(t)) return 0;
    while (t--) {
        int n;
        uint32_t p;
        int q;
        fs.readInt(n);
        fs.readInt(p);
        fs.readInt(q);
        uint32_t p0 = p;

        vector<uint32_t> a(n);
        for (int i = 0; i < n; i++) fs.readInt(a[i]);

        int m = q / 64 + 2;
        vector<uint32_t> b(m);
        for (int i = 0; i < m; i++) fs.readInt(b[i]);

        // Factorize p into prime powers
        vector<uint32_t> prime;
        vector<uint8_t> expP;
        vector<uint32_t> mod; // prime power
        uint32_t tmpP = p0;
        for (uint32_t d = 2; (uint64_t)d * d <= tmpP; d += (d == 2 ? 1 : 2)) {
            if (tmpP % d == 0) {
                int cnt = 0;
                while (tmpP % d == 0) { tmpP /= d; cnt++; }
                prime.push_back(d);
                expP.push_back((uint8_t)cnt);
                uint64_t pp = 1;
                for (int i = 0; i < cnt; i++) pp *= d;
                mod.push_back((uint32_t)pp);
            }
        }
        if (tmpP > 1) {
            prime.push_back(tmpP);
            expP.push_back(1);
            mod.push_back(tmpP);
        }
        int k = (int)prime.size();
        int N = n + 1;

        // Precompute integer powers for dividing
        vector<array<uint32_t, 31>> powInt(k);
        for (int j = 0; j < k; j++) {
            powInt[j][0] = 1;
            for (int e = 1; e <= 30; e++) {
                uint64_t v = (uint64_t)powInt[j][e - 1] * prime[j];
                powInt[j][e] = (v > 0xFFFFFFFFu ? 0u : (uint32_t)v);
            }
        }

        // Precompute prime^e mod primePower for e < expP
        vector<vector<uint32_t>> powSmall(k);
        for (int j = 0; j < k; j++) {
            int emax = expP[j];
            powSmall[j].assign(emax, 1);
            for (int e = 1; e < emax; e++) {
                powSmall[j][e] = (uint64_t)powSmall[j][e - 1] * prime[j] % mod[j];
            }
        }

        // CRT coefficients
        vector<uint32_t> coef(k);
        for (int j = 0; j < k; j++) {
            uint32_t mj = mod[j];
            uint32_t M = p0 / mj;
            uint32_t inv = (uint32_t)modInv(M % mj, mj);
            coef[j] = (uint64_t)M * inv % p0;
        }

        // zero prefix
        vector<uint32_t> zeroPref(N, 0);

        // exponent prefixes and per-element valuations
        vector<uint32_t> expPref((size_t)k * N, 0);
        vector<uint8_t> vcnt((size_t)k * n, 0);

        for (int i = 0; i < n; i++) {
            zeroPref[i + 1] = zeroPref[i] + (a[i] == 0);
            if (a[i] == 0) {
                for (int j = 0; j < k; j++) {
                    expPref[(size_t)j * N + (i + 1)] = expPref[(size_t)j * N + i];
                    vcnt[(size_t)j * n + i] = 0;
                }
                continue;
            }
            uint32_t x = a[i];
            for (int j = 0; j < k; j++) {
                uint32_t pj = prime[j];
                uint8_t cnt = 0;
                while (x % pj == 0) { x /= pj; cnt++; }
                vcnt[(size_t)j * n + i] = cnt;
                expPref[(size_t)j * N + (i + 1)] = expPref[(size_t)j * N + i] + cnt;
            }
        }

        // prefix products and inverse prefix products for each prime power modulus
        vector<uint32_t> pref((size_t)k * N, 1);
        vector<uint32_t> invPref((size_t)k * N, 1);
        vector<uint32_t> val(n);

        for (int j = 0; j < k; j++) {
            uint32_t mj = mod[j];
            uint32_t *prefj = &pref[(size_t)j * N];
            uint32_t *invj  = &invPref[(size_t)j * N];
            prefj[0] = 1;
            for (int i = 0; i < n; i++) {
                uint32_t v = 1;
                if (a[i] != 0) {
                    uint8_t cnt = vcnt[(size_t)j * n + i];
                    uint32_t div = powInt[j][cnt];
                    uint32_t reduced = a[i] / div;
                    v = reduced % mj;
                }
                val[i] = v;
                prefj[i + 1] = (uint64_t)prefj[i] * v % mj;
            }
            invj[n] = (uint32_t)modInv(prefj[n], mj);
            for (int i = n - 1; i >= 0; i--) {
                invj[i] = (uint64_t)invj[i + 1] * val[i] % mj;
            }
        }

        uint32_t x = 0;
        uint32_t l = 0, r = 0;

        for (int i = 0; i < q; i++) {
            if ((i & 63) == 0) {
                uint64_t xx = x;
                l = (uint32_t)((b[i / 64] + xx) % (uint64_t)n);
                r = (uint32_t)((b[i / 64 + 1] + xx) % (uint64_t)n);
            } else {
                l = (uint32_t)((l + (uint64_t)x) % (uint64_t)n);
                r = (uint32_t)((r + (uint64_t)x) % (uint64_t)n);
            }
            if (l > r) swap(l, r);

            uint32_t ans;
            if (zeroPref[r + 1] != zeroPref[l]) {
                ans = 0;
            } else {
                uint64_t resP = 0;
                for (int j = 0; j < k; j++) {
                    uint32_t mj = mod[j];
                    uint32_t e = expPref[(size_t)j * N + (r + 1)] - expPref[(size_t)j * N + l];
                    uint32_t rj = 0;
                    if (e < expP[j]) {
                        uint32_t *prefj = &pref[(size_t)j * N];
                        uint32_t *invj  = &invPref[(size_t)j * N];
                        uint32_t prod = (uint64_t)prefj[r + 1] * invj[l] % mj;
                        rj = (uint64_t)prod * powSmall[j][e] % mj;
                    }
                    resP += (uint64_t)rj * coef[j];
                    resP %= p0;
                }
                ans = (uint32_t)resP;
            }

            x = ans + 1;
            if (x >= p0) x -= p0;
        }

        cout << x % p0 << '\n';
    }
    return 0;
}