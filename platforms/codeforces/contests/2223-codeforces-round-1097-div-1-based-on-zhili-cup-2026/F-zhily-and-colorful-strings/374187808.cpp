#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int G = 3;
const int MAXK = 200000 + 5;

int fact[MAXK], invfact[MAXK], invint[MAXK];

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int addmod(int a, int b) {
    a += b;
    if (a >= MOD) a -= MOD;
    return a;
}

int submod(int a, int b) {
    a -= b;
    if (a < 0) a += MOD;
    return a;
}

void ntt(vector<int>& a, bool invert) {
    int n = a.size();

    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;

        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modpow(G, (MOD - 1) / len);
        if (invert) wlen = modpow(wlen, MOD - 2);

        for (int i = 0; i < n; i += len) {
            long long w = 1;
            int half = len >> 1;

            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = a[i + j + half] * w % MOD;

                a[i + j] = addmod(u, v);
                a[i + j + half] = submod(u, v);

                w = w * wlen % MOD;
            }
        }
    }

    if (invert) {
        int inv_n = modpow(n, MOD - 2);
        for (int& x : a) {
            x = 1LL * x * inv_n % MOD;
        }
    }
}

vector<int> multiply_poly(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return {};

    if (1LL * a.size() * b.size() <= 6000) {
        vector<int> res(a.size() + b.size() - 1);

        for (int i = 0; i < (int)a.size(); i++) {
            if (!a[i]) continue;

            for (int j = 0; j < (int)b.size(); j++) {
                if (!b[j]) continue;

                res[i + j] = (res[i + j] + 1LL * a[i] * b[j]) % MOD;
            }
        }

        return res;
    }

    int need = a.size() + b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;

    vector<int> fa(a.begin(), a.end());
    vector<int> fb(b.begin(), b.end());

    fa.resize(n);
    fb.resize(n);

    ntt(fa, false);
    ntt(fb, false);

    for (int i = 0; i < n; i++) {
        fa[i] = 1LL * fa[i] * fb[i] % MOD;
    }

    ntt(fa, true);
    fa.resize(need);

    return fa;
}

vector<int> product_range(vector<vector<int>>& polys, int l, int r) {
    if (l == r) return polys[l];

    int mid = (l + r) / 2;

    vector<int> left = product_range(polys, l, mid);
    vector<int> right = product_range(polys, mid + 1, r);

    return multiply_poly(left, right);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i < MAXK; i++) {
        fact[i] = 1LL * fact[i - 1] * i % MOD;
    }

    invfact[MAXK - 1] = modpow(fact[MAXK - 1], MOD - 2);
    for (int i = MAXK - 2; i >= 0; i--) {
        invfact[i] = 1LL * invfact[i + 1] * (i + 1) % MOD;
    }

    invint[1] = 1;
    for (int i = 2; i < MAXK; i++) {
        invint[i] = 1LL * (MOD - MOD / i) * invint[MOD % i] % MOD;
    }

    int T;
    cin >> T;

    while (T--) {
        int m;
        cin >> m;

        struct Item {
            long long n, c, d;
        };

        vector<Item> items(m);

        bool bad = false;
        long long N = 0;
        int K = 0;

        for (int i = 0; i < m; i++) {
            long long n, c, d;
            cin >> n >> c >> d;

            items[i] = {n, c, d};

            if (n % d != 0) {
                bad = true;
            } else {
                int k = n / d;
                K += k;
                N += n;
            }
        }

        if (bad) {
            cout << 0 << '\n';
            continue;
        }

        vector<vector<int>> polys;
        polys.reserve(m);

        for (auto [n, c, d] : items) {
            int k = n / d;
            long long q = n - k; // q = (d - 1) * k

            vector<int> pow_c(k + 1, 1);
            int cm = c % MOD;

            for (int r = 1; r <= k; r++) {
                pow_c[r] = 1LL * pow_c[r - 1] * cm % MOD;
            }

            vector<int> p(k + 1, 0);

            // comb = C(q + s - 1, s)
            long long comb = 1;
            int inv_k = invint[k];

            for (int s = 0; s <= k - 1; s++) {
                if (s > 0) {
                    comb = comb * ((q + s - 1) % MOD) % MOD * invint[s] % MOD;
                }

                int r = k - s;

                long long coef = comb;
                coef = coef * r % MOD * inv_k % MOD;

                if (s & 1) {
                    coef = (MOD - coef) % MOD;
                }

                coef = coef * pow_c[r] % MOD;
                coef = coef * invfact[r] % MOD;

                p[r] = coef;
            }

            polys.push_back(move(p));
        }

        vector<int> product = product_range(polys, 0, (int)polys.size() - 1);

        long long nmod = N % MOD;
        long long falling = 1;
        long long ans = 0;

        for (int r = 1; r < (int)product.size(); r++) {
            if (r > 1) {
                falling = falling * ((nmod - (r - 2)) % MOD + MOD) % MOD;
            }

            ans = (ans + 1LL * product[r] * falling) % MOD;
        }

        cout << ans << '\n';
    }

    return 0;
}