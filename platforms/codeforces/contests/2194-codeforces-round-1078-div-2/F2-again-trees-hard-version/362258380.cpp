#include <bits/stdc++.h>
using namespace std;

// Montgomery arithmetic for MOD = 1e9+7, R = 2^32
static constexpr uint32_t MOD = 1000000007u;
static constexpr uint32_t INV = 2226617417u;      // -MOD^{-1} mod 2^32
static constexpr uint32_t R_MOD = 294967268u;     // 2^32 mod MOD
static constexpr uint32_t R2_MOD = 582344008u;    // (2^32)^2 mod MOD

static inline uint32_t mont_mul(uint32_t a, uint32_t b) {
    uint64_t t = (uint64_t)a * b;
    uint32_t m = (uint32_t)t * INV;
    uint64_t u = (t + (uint64_t)m * MOD) >> 32;
    if (u >= MOD) u -= MOD;
    return (uint32_t)u;
}
static inline uint32_t mont_add(uint32_t a, uint32_t b) {
    uint32_t s = a + b;
    if (s >= MOD) s -= MOD;
    return s;
}
static inline uint32_t mont_sub(uint32_t a, uint32_t b) {
    return (a >= b) ? (a - b) : (a + MOD - b);
}
static inline uint32_t to_mont(uint32_t x) {
    return mont_mul(x, R2_MOD);
}
static inline uint32_t from_mont(uint32_t x) {
    return mont_mul(x, 1u);
}

static uint32_t modpow_u32(uint32_t a, uint32_t e) {
    uint64_t r = 1, x = a;
    while (e) {
        if (e & 1) r = (r * x) % MOD;
        x = (x * x) % MOD;
        e >>= 1;
    }
    return (uint32_t)r;
}

static inline void fwht_xor(vector<uint32_t> &a) {
    int n = (int)a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            uint32_t *p = a.data() + i;
            for (int j = 0; j < len; ++j) {
                uint32_t u = p[j];
                uint32_t v = p[j + len];
                p[j] = mont_add(u, v);
                p[j + len] = mont_sub(u, v);
            }
        }
    }
}

struct XorBasis {
    uint32_t val[30];
    uint16_t mask[30];
    int dim;
    void clear() {
        memset(val, 0, sizeof(val));
        memset(mask, 0, sizeof(mask));
        dim = 0;
    }
    void add(uint32_t x) {
        uint32_t y = x;
        uint16_t m = 0;
        for (int b = 29; b >= 0; --b) {
            if (((y >> b) & 1u) == 0u) continue;
            if (val[b]) {
                y ^= val[b];
                m ^= mask[b];
            } else {
                val[b] = y;
                mask[b] = (uint16_t)(m | (1u << dim));
                dim++;
                return;
            }
        }
    }
    int repr(uint32_t x) const {
        uint32_t y = x;
        uint16_t m = 0;
        for (int b = 29; b >= 0; --b) {
            if (((y >> b) & 1u) == 0u) continue;
            if (!val[b]) return -1;
            y ^= val[b];
            m ^= mask[b];
        }
        return (int)m;
    }
};

struct FastScanner {
    static constexpr size_t BUFSIZE = 1 << 20;
    uint8_t buf[BUFSIZE];
    size_t idx = 0, size = 0;
    inline uint8_t read() {
        if (idx >= size) {
            size = fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (!size) return 0;
        }
        return buf[idx++];
    }
    template <class T>
    bool readInt(T &out) {
        uint8_t c;
        do {
            c = read();
            if (!c) return false;
        } while (c <= ' ');
        T val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = read();
        }
        out = val;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastScanner fs;
    int T;
    if (!fs.readInt(T)) return 0;

    while (T--) {
        int n, k;
        fs.readInt(n);
        fs.readInt(k);

        vector<int> head(n, -1);
        vector<int> to(2 * (n - 1));
        vector<int> nxt(2 * (n - 1));
        int ec = 0;
        auto add_edge = [&](int u, int v) {
            to[ec] = v;
            nxt[ec] = head[u];
            head[u] = ec++;
        };
        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            fs.readInt(u);
            fs.readInt(v);
            --u; --v;
            add_edge(u, v);
            add_edge(v, u);
        }

        vector<uint32_t> a(n);
        for (int i = 0; i < n; ++i) {
            uint32_t x; fs.readInt(x);
            a[i] = x;
        }
        vector<uint32_t> b(k);
        for (int i = 0; i < k; ++i) {
            uint32_t x; fs.readInt(x);
            b[i] = x;
        }

        XorBasis basis;
        basis.clear();
        for (auto x : b) basis.add(x);
        int d = basis.dim;
        int M = 1 << d;

        // parity for 0..M-1
        vector<uint8_t> parity(M);
        parity[0] = 0;
        for (int i = 1; i < M; ++i) parity[i] = (uint8_t)(parity[i >> 1] ^ (i & 1));

        // Indicator of B in coord space
        vector<uint32_t> Bhat(M, 0);
        for (int i = 0; i < k; ++i) {
            int m = basis.repr(b[i]);
            if (m >= 0) Bhat[m] = mont_add(Bhat[m], to_mont(1));
        }
        // FWHT(B)
        fwht_xor(Bhat);

        uint32_t invM = modpow_u32((uint32_t)M, MOD - 2);
        uint32_t invM_mont = to_mont(invM);
        uint32_t one_mont = R_MOD; // 1 in Montgomery form

        // parent + postorder
        vector<int> parent(n, -1), it(n, -1), post;
        post.reserve(n);
        vector<int> st;
        st.reserve(n);
        parent[0] = 0;
        it[0] = head[0];
        st.push_back(0);
        while (!st.empty()) {
            int v = st.back();
            int &e = it[v];
            while (e != -1 && to[e] == parent[v]) e = nxt[e];
            if (e == -1) {
                post.push_back(v);
                st.pop_back();
            } else {
                int u = to[e];
                e = nxt[e];
                parent[u] = v;
                it[u] = head[u];
                st.push_back(u);
            }
        }

        // subtree XOR and mask
        vector<uint32_t> subX(n);
        vector<int> subMask(n);
        for (int v : post) {
            uint32_t x = a[v];
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int u = to[e];
                if (u == parent[v]) continue;
                x ^= subX[u];
            }
            subX[v] = x;
            subMask[v] = basis.repr(x);
        }

        // dp_hat stored in Montgomery, flat
        vector<uint32_t> dp_hat((size_t)n * (size_t)M);
        vector<uint32_t> C(n, 0); // cut scalar in Montgomery

        // bottom-up DP
        for (int v : post) {
            uint32_t *dv = dp_hat.data() + (size_t)v * M;
            // init all ones (FWHT(delta_0))
            for (int i = 0; i < M; ++i) dv[i] = one_mont;

            // multiply children messages (pointwise in FWHT domain)
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int u = to[e];
                if (u == parent[v]) continue;
                const uint32_t *du = dp_hat.data() + (size_t)u * M;
                uint32_t cu = C[u];
                int su = subMask[u];

                if (cu == 0 || su < 0) {
                    for (int i = 0; i < M; ++i) {
                        dv[i] = mont_mul(dv[i], du[i]);
                    }
                } else {
                    uint32_t neg_cu = MOD - cu;
                    for (int i = 0; i < M; ++i) {
                        uint32_t add = parity[i & su] ? neg_cu : cu; // ±cu
                        uint32_t inside = mont_add(du[i], add);      // du[i] + sign*cu
                        dv[i] = mont_mul(dv[i], inside);
                    }
                }
            }

            // compute C[v] = (dp * I_B)[subMask[v]] using one dot-product in FWHT domain
            int sv = subMask[v];
            if (sv < 0) {
                C[v] = 0;
            } else {
                uint32_t sum = 0;
                for (int i = 0; i < M; ++i) {
                    uint32_t term = mont_mul(dv[i], Bhat[i]);
                    if (parity[i & sv]) term = (term == 0 ? 0u : (MOD - term));
                    sum = mont_add(sum, term);
                }
                C[v] = mont_mul(sum, invM_mont);
            }
        }

        uint32_t ans = from_mont(C[0]);
        cout << ans << '\n';
    }
    return 0;
}
