#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int G = 3;

long long mod_pow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

struct NTT {
    void ntt(vector<int>& a, bool invert) {
        int n = (int)a.size();
        static vector<int> rev;
        static vector<int> roots{0, 1};

        if ((int)rev.size() != n) {
            int lg = __builtin_ctz(n);
            rev.assign(n, 0);
            for (int i = 0; i < n; i++) {
                rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (lg - 1));
            }
        }
        if ((int)roots.size() < n) {
            int k = __builtin_ctz((int)roots.size());
            roots.resize(n);
            while ((1 << k) < n) {
                int z = (int)mod_pow(G, (MOD - 1) >> (k + 1));
                for (int i = 1 << (k - 1); i < (1 << k); i++) {
                    roots[2 * i] = roots[i];
                    roots[2 * i + 1] = (int)((long long)roots[i] * z % MOD);
                }
                k++;
            }
        }

        for (int i = 0; i < n; i++) {
            if (i < rev[i]) swap(a[i], a[rev[i]]);
        }

        for (int len = 1; len < n; len <<= 1) {
            for (int i = 0; i < n; i += 2 * len) {
                for (int j = 0; j < len; j++) {
                    int u = a[i + j];
                    int v = (int)((long long)a[i + j + len] * roots[len + j] % MOD);
                    a[i + j] = u + v;
                    if (a[i + j] >= MOD) a[i + j] -= MOD;
                    a[i + j + len] = u - v;
                    if (a[i + j + len] < 0) a[i + j + len] += MOD;
                }
            }
        }

        if (invert) {
            reverse(a.begin() + 1, a.end());
            int inv_n = (int)mod_pow(n, MOD - 2);
            for (int &x : a) x = (int)((long long)x * inv_n % MOD);
        }
    }

    vector<int> multiply(vector<int> a, vector<int> b) {
        if (a.empty() || b.empty()) return {};
        int need = (int)a.size() + (int)b.size() - 1;
        int n = 1;
        while (n < need) n <<= 1;
        a.resize(n);
        b.resize(n);
        ntt(a, false);
        ntt(b, false);
        for (int i = 0; i < n; i++) a[i] = (int)((long long)a[i] * b[i] % MOD);
        ntt(a, true);
        a.resize(need);
        return a;
    }
} ntt;

vector<int> mu_sieve(int N) {
    vector<int> mu(N + 1), lp(N + 1), primes;
    mu[1] = 1;
    for (int i = 2; i <= N; i++) {
        if (!lp[i]) {
            lp[i] = i;
            primes.push_back(i);
            mu[i] = -1;
        }
        for (int p : primes) {
            long long v = 1LL * p * i;
            if (v > N) break;
            lp[v] = p;
            if (i % p == 0) {
                mu[v] = 0;
                break;
            } else {
                mu[v] = -mu[i];
            }
        }
    }
    return mu;
}

// corr[r] = sum_t X[t] * Y[(t-r) mod p]
vector<int> cyclic_corr(const vector<int>& X, const vector<int>& Y) {
    int p = (int)X.size();
    vector<int> xr(p), y2(2 * p);
    for (int i = 0; i < p; i++) xr[p - 1 - i] = X[i];
    for (int i = 0; i < p; i++) y2[i] = y2[i + p] = Y[i];

    vector<int> conv = ntt.multiply(xr, y2);
    vector<int> corr(p);

    for (int r = 0; r < p; r++) {
        int s = (p - r) % p;   // window start in Y+Y
        corr[r] = conv[p - 1 + s];
    }
    return corr;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXM = 200000; // n <= 4e5 => m <= 2e5
    static vector<int> mu = mu_sieve(MAXM);
    static vector<int> pw2(MAXM + 1), inv(MAXM + 1);

    pw2[0] = 1;
    for (int i = 1; i <= MAXM; i++) pw2[i] = (long long)pw2[i - 1] * 2 % MOD;

    inv[1] = 1;
    for (int i = 2; i <= MAXM; i++) {
        inv[i] = MOD - (long long)(MOD / i) * inv[MOD % i] % MOD;
    }

    int tc;
    cin >> tc;
    while (tc--) {
        int n;
        string T;
        cin >> n >> T;

        int m = n / 2;
        string L = T.substr(0, m);
        string R = T.substr(m);

        vector<int> divs;
        for (int d = 1; 1LL * d * d <= m; d++) {
            if (m % d == 0) {
                divs.push_back(d);
                if (d * d != m) divs.push_back(m / d);
            }
        }
        sort(divs.begin(), divs.end());

        vector<int> F((int)divs.size(), 0);

        for (int id = 0; id < (int)divs.size(); id++) {
            int p = divs[id];

            vector<int> cntAa(p, 0), cntAb(p, 0), cntBa(p, 0), cntBb(p, 0);

            for (int i = 0; i < m; i++) {
                int r = i % p;

                if (L[i] == 'a') cntAa[r]++;
                else if (L[i] == 'b') cntAb[r]++;

                if (R[i] == 'a') cntBa[r]++;
                else if (R[i] == 'b') cntBb[r]++;
            }

            vector<int> Aa(p), Ab(p), Aq(p), Ba(p), Bb(p), Bq(p);
            bool badResidue = false;

            for (int r = 0; r < p; r++) {
                if (cntAa[r] && cntAb[r]) { badResidue = true; break; }
                if (cntBa[r] && cntBb[r]) { badResidue = true; break; }

                Aa[r] = (cntAa[r] > 0);
                Ab[r] = (cntAb[r] > 0);
                Aq[r] = (!Aa[r] && !Ab[r]);

                Ba[r] = (cntBa[r] > 0);
                Bb[r] = (cntBb[r] > 0);
                Bq[r] = (!Ba[r] && !Bb[r]);
            }

            if (badResidue) {
                F[id] = 0;
                continue;
            }

            vector<int> c_ab = cyclic_corr(Aa, Bb); // conflicts a-b
            vector<int> c_ba = cyclic_corr(Ab, Ba); // conflicts b-a
            vector<int> c_qq = cyclic_corr(Aq, Bq); // free positions

            long long sum = 0;
            for (int r = 0; r < p; r++) {
                if (c_ab[r] + c_ba[r] == 0) {
                    sum += pw2[c_qq[r]];
                    if (sum >= MOD) sum -= MOD;
                }
            }
            F[id] = (int)sum;
        }

        // Möbius inversion:
        // F[p] = sum_{d|p} ans_exact[d] * (p/d)
        // Let B[p] = F[p]/p, C[d] = ans_exact[d]/d
        // Then B[p] = sum_{d|p} C[d], so C = mu * B
        vector<int> B((int)divs.size()), C((int)divs.size()), ansExact((int)divs.size());

        for (int i = 0; i < (int)divs.size(); i++) {
            int p = divs[i];
            B[i] = (long long)F[i] * inv[p] % MOD;
        }

        for (int i = 0; i < (int)divs.size(); i++) {
            int p = divs[i];
            long long val = 0;
            for (int j = 0; j < (int)divs.size(); j++) {
                int q = divs[j];
                if (p % q) continue;
                int d = p / q;
                if (mu[d] == 0) continue;
                if (mu[d] == 1) val += B[j];
                else val -= B[j];
            }
            val %= MOD;
            if (val < 0) val += MOD;
            C[i] = (int)val;
            ansExact[i] = (long long)p * C[i] % MOD;
        }

        long long ans = 0;
        for (int x : ansExact) {
            ans += x;
            if (ans >= MOD) ans -= MOD;
        }
        cout << ans % MOD << '\n';
    }

    return 0;
}