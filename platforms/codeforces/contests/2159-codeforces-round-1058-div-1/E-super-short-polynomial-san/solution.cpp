
#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 1'000'000'007;
static constexpr int MAXN = 300'000;
static constexpr int B = 750;

long long modpow(long long a, long long e) {
    long long r = 1;

    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }

    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, c;
    cin >> a >> b >> c;

    int q;
    cin >> q;

    const int maxK = 2 * MAXN;

    vector<int> inv(maxK + 1), invDen(maxK + 1);

    inv[1] = 1;

    for (int i = 2; i <= maxK; ++i) {
        inv[i] = MOD -
            (long long)(MOD / i) * inv[MOD % i] % MOD;
    }

    long long invC = modpow(c, MOD - 2);

    for (int i = 1; i <= maxK; ++i) {
        invDen[i] = (long long)inv[i] * invC % MOD;
    }

    // small[r][k] = [x^k](a*x^2+b*x+c)^r.
    vector<vector<int>> small(B);
    small[0] = {1};

    for (int r = 1; r < B; ++r) {
        const vector<int>& prev = small[r - 1];
        vector<int> cur(2 * r + 1, 0);

        for (int j = 0; j < (int)prev.size(); ++j) {
            cur[j] = (
                cur[j] + (long long)c * prev[j]
            ) % MOD;

            cur[j + 1] = (
                cur[j + 1] + (long long)b * prev[j]
            ) % MOD;

            cur[j + 2] = (
                cur[j + 2] + (long long)a * prev[j]
            ) % MOD;
        }

        small[r] = move(cur);
    }

    const int blocks = MAXN / B;

    // big[t][k] = [x^k] G(t*B,x), for k <= 2*t*B.
    vector<vector<int>> big(blocks + 1);
    vector<int> sumPow(blocks + 1);

    int s = (int)(((long long)a + b + c) % MOD);
    long long blockSum = modpow(s, B);

    sumPow[0] = 1;

    for (int t = 1; t <= blocks; ++t) {
        sumPow[t] = (long long)sumPow[t - 1] * blockSum % MOD;
    }

    for (int t = 0; t <= blocks; ++t) {
        int m = t * B;
        vector<int> f(2 * m + 1, 0);

        if (m == 0) {
            f[0] = 1;
        } else {
            long long cp = modpow(c, m - 1);

            f[0] = cp * c % MOD;
            f[1] = (long long)(m % MOD) * b % MOD * cp % MOD;

            // Differential-equation recurrence for F(m,x):
            // k*c*f[k] = (m-k+1)*b*f[k-1]
            //          + (2*m-k+2)*a*f[k-2].
            for (int k = 2; k <= 2 * m; ++k) {
                long long x =
                    (long long)(m - k + 1) * b % MOD;

                if (x < 0) x += MOD;

                long long y =
                    (long long)(2 * m - k + 2) * a % MOD;

                long long numerator =
                    (x * f[k - 1] + y * f[k - 2]) % MOD;

                f[k] = numerator * invDen[k] % MOD;
            }
        }

        // Prefix sums turn F(m,x) into G(m,x)=F(m,x)/(1-x).
        int pref = 0;

        for (int& val : f) {
            pref += val;
            if (pref >= MOD) pref -= MOD;
            val = pref;
        }

        big[t] = move(f);
    }

    int last = 0;

    while (q--) {
        int nn, kk;
        cin >> nn >> kk;

        // Online query decoding.
        int n = nn ^ last;
        int k = kk ^ last;

        int t = n / B;
        int r = n % B;

        const auto& rem = small[r];
        const auto& base = big[t];

        int degreeBase = 2 * (t * B);
        int limit = min(k, (int)rem.size() - 1);

        long long acc = 0;
        int cnt = 0;

        for (int i = 0; i <= limit; ++i) {
            int idx = k - i;

            // Coefficients of G(m,x) stay constant beyond degree 2m.
            int coef = (idx <= degreeBase)
                ? base[idx]
                : sumPow[t];

            acc += (long long)rem[i] * coef;

            // Reduce every 8 terms to avoid 64-bit overflow.
            if (++cnt == 8) {
                acc %= MOD;
                cnt = 0;
            }
        }

        int ans = acc % MOD;

        cout << ans << '\n';
        last = ans;
    }

    return 0;
}
