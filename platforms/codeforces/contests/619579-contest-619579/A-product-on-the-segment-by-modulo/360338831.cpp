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
        if (c == '-') {
            neg = true;
            c = readChar();
        }

        T val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = readChar();
        }
        out = neg ? -val : val;
        return true;
    }
};

static inline long long modInv(long long a, long long mod) {
    // extended gcd, iterative
    long long b = mod, u = 1, v = 0;
    while (b) {
        long long t = a / b;
        a -= t * b; swap(a, b);
        u -= t * v; swap(u, v);
    }
    // a is gcd, must be 1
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
        const uint32_t p0 = p;

        vector<uint32_t> a(n);
        for (int i = 0; i < n; i++) fs.readInt(a[i]);

        int m = q / 64 + 2;
        vector<uint32_t> b(m);
        for (int i = 0; i < m; i++) fs.readInt(b[i]);

        // Factorize p into prime powers
        uint32_t tempP = p0;
        vector<uint32_t> prime;
        vector<uint32_t> primePowMod;
        vector<uint8_t> primeExpInP;

        for (uint32_t d = 2; (uint64_t)d * d <= tempP; d += (d == 2 ? 1 : 2)) {
            if (tempP % d == 0) {
                uint8_t cnt = 0;
                uint32_t mod = 1;
                while (tempP % d == 0) {
                    tempP /= d;
                    cnt++;
                    mod *= d;
                }
                prime.push_back(d);
                primePowMod.push_back(mod);
                primeExpInP.push_back(cnt);
            }
        }
        if (tempP > 1) {
            prime.push_back(tempP);
            primePowMod.push_back(tempP);
            primeExpInP.push_back(1);
        }
        int k = (int)prime.size();

        // Precompute CRT coefficients: coef[j] = (p/modj) * inv(p/modj mod modj) mod p
        vector<uint64_t> coef(k);
        for (int j = 0; j < k; j++) {
            uint32_t modj = primePowMod[j];
            uint32_t M = p0 / modj;
            uint32_t inv = (uint32_t)modInv(M % modj, modj);
            coef[j] = (uint64_t)M * inv % p0;
        }

        // precompute prime integer powers up to 30 for dividing
        vector<array<uint32_t, 31>> primePowInt(k);
        for (int j = 0; j < k; j++) {
            primePowInt[j][0] = 1;
            for (int e = 1; e <= 30; e++) {
                uint64_t v = (uint64_t)primePowInt[j][e - 1] * prime[j];
                primePowInt[j][e] = (v > 1000000000ULL ? primePowInt[j][e - 1] : (uint32_t)v);
            }
        }

        // Precompute pj^e mod pj^cj for e < cj (tiny array)
        vector<vector<uint32_t>> powSmall(k);
        for (int j = 0; j < k; j++) {
            uint32_t modj = primePowMod[j];
            int cj = primeExpInP[j];
            powSmall[j].assign(cj, 1);
            for (int e = 1; e < cj; e++) {
                powSmall[j][e] = (uint64_t)powSmall[j][e - 1] * prime[j] % modj;
            }
        }

        const int SZ = n + 1;
        vector<uint32_t> zeroPref(SZ, 0);

        // cntArr[j*n+i] = v_{prime[j]}(a[i]) (0 for a[i]==0)
        vector<uint8_t> cntArr((size_t)k * n);
        vector<uint32_t> expPref((size_t)k * SZ, 0);

        for (int i = 0; i < n; i++) {
            zeroPref[i + 1] = zeroPref[i] + (a[i] == 0);
            if (a[i] == 0) {
                for (int j = 0; j < k; j++) {
                    cntArr[(size_t)j * n + i] = 0;
                    expPref[(size_t)j * SZ + (i + 1)] = expPref[(size_t)j * SZ + i];
                }
                continue;
            }
            uint32_t tmp = a[i];
            for (int j = 0; j < k; j++) {
                uint32_t pj = prime[j];
                uint8_t cnt = 0;
                while (tmp % pj == 0) {
                    tmp /= pj;
                    cnt++;
                }
                cntArr[(size_t)j * n + i] = cnt;
                expPref[(size_t)j * SZ + (i + 1)] = expPref[(size_t)j * SZ + i] + cnt;
            }
        }

        // Prefix products and their inverses for each modulus
        vector<uint32_t> pref((size_t)k * SZ);
        vector<uint32_t> invPref((size_t)k * SZ);

        vector<uint32_t> val(n);
        for (int j = 0; j < k; j++) {
            uint32_t modj = primePowMod[j];
            uint32_t *prefj = &pref[(size_t)j * SZ];
            uint32_t *invj  = &invPref[(size_t)j * SZ];
            prefj[0] = 1;
            for (int i = 0; i < n; i++) {
                uint32_t v;
                if (a[i] == 0) {
                    v = 1;
                } else {
                    uint8_t cnt = cntArr[(size_t)j * n + i];
                    uint32_t div = primePowInt[j][cnt];
                    uint32_t reduced = a[i] / div;
                    v = reduced % modj;
                }
                val[i] = v;
                prefj[i + 1] = (uint64_t)prefj[i] * v % modj;
            }
            invj[n] = (uint32_t)modInv(prefj[n], modj);
            for (int i = n - 1; i >= 0; i--) {
                invj[i] = (uint64_t)invj[i + 1] * val[i] % modj;
            }
        }

        uint32_t x = 0;
        uint32_t l = 0, r = 0;

        for (int i = 0; i < q; i++) {
            if ((i & 63) == 0) {
                uint64_t add = x;
                l = (uint32_t)((b[i / 64] + add) % (uint64_t)n);
                r = (uint32_t)((b[i / 64 + 1] + add) % (uint64_t)n);
            } else {
                l += x;
                if (l >= (uint32_t)n) l %= (uint32_t)n;
                r += x;
                if (r >= (uint32_t)n) r %= (uint32_t)n;
            }
            if (l > r) swap(l, r);

            uint32_t ans;
            if (zeroPref[r + 1] != zeroPref[l]) {
                ans = 0;
            } else {
                uint64_t acc = 0;
                for (int j = 0; j < k; j++) {
                    int cj = primeExpInP[j];
                    uint32_t e = expPref[(size_t)j * SZ + (r + 1)] - expPref[(size_t)j * SZ + l];
                    uint32_t resj = 0;
                    if (e < (uint32_t)cj) {
                        uint32_t modj = primePowMod[j];
                        uint32_t *prefj = &pref[(size_t)j * SZ];
                        uint32_t *invj  = &invPref[(size_t)j * SZ];
                        uint32_t prod = (uint64_t)prefj[r + 1] * invj[l] % modj;
                        resj = (uint64_t)prod * powSmall[j][e] % modj;
                    }
                    acc += (uint64_t)resj * coef[j];
                    acc %= p0;
                }
                ans = (uint32_t)acc;
            }
            x = ans + 1;
            if (x >= p0) x -= p0;
        }

        cout << x % p0 << '\n';
    }

    return 0;
}