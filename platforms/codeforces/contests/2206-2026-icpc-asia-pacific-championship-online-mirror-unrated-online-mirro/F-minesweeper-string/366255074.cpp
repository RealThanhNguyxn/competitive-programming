#include <bits/stdc++.h>
using namespace std;

using ll = long long;

static const int MOD = 998244353;
static const int G = 3;

ll mod_pow(ll a, ll e) {
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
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
        int wlen = (int)mod_pow(G, (MOD - 1) / len);
        if (invert) wlen = (int)mod_pow(wlen, MOD - 2);

        for (int i = 0; i < n; i += len) {
            ll w = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j];
                int v = (int)(a[i + j + len / 2] * w % MOD);
                a[i + j] = u + v;
                if (a[i + j] >= MOD) a[i + j] -= MOD;
                a[i + j + len / 2] = u - v;
                if (a[i + j + len / 2] < 0) a[i + j + len / 2] += MOD;
                w = w * wlen % MOD;
            }
        }
    }

    if (invert) {
        int inv_n = (int)mod_pow(n, MOD - 2);
        for (int& x : a) x = (int)(1LL * x * inv_n % MOD);
    }
}

vector<int> convolution(vector<int> a, vector<int> b) {
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    a.resize(n);
    b.resize(n);

    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = (int)(1LL * a[i] * b[i] % MOD);
    ntt(a, true);

    a.resize(need);
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;

    vector<ll> d(n);
    for (int i = 0; i < n; i++) d[i] = s[i] - '0';

    ll sum_d = 0;
    for (ll x : d) sum_d += x;
    ll base = 4LL * sum_d;

    // Prefix sums for top/bottom reductions
    vector<ll> pref(n + 1, 0);
    for (int i = 0; i < n; i++) pref[i + 1] = pref[i] + d[i];

    // Horizontal-pair values
    vector<ll> pairv(max(0, n - 1), 0);
    ll all_pairs = 0;
    for (int i = 0; i + 1 < n; i++) {
        if (d[i] != 0 && d[i + 1] != 0) {
            pairv[i] = d[i] + d[i + 1];
            all_pairs += pairv[i];
        }
    }

    // Vertical reductions via one convolution
    vector<int> P(n), Q(n);
    for (int i = 0; i < n; i++) {
        P[i] = (int)d[i];
        Q[n - 1 - i] = (d[i] != 0 ? 1 : 0);
    }
    vector<int> conv = convolution(P, Q);

    vector<ll> vertical(n + 1, 0);
    for (int w = 1; w <= n; w++) {
        ll cur = 0;
        if (n - 1 - w >= 0) cur += conv[n - 1 - w];
        if (n - 1 + w < (int)conv.size()) cur += conv[n - 1 + w];
        vertical[w] = cur;
    }

    // Divisor-style accumulations
    vector<ll> left_col(n + 1, 0), right_col(n + 1, 0), split_pair(n + 1, 0);

    for (int w = 1; w <= n; w++) {
        for (int t = w; t <= n; t += w) {
            right_col[w] += d[t - 1];          // p+1 divisible by w
            if (t < n) {
                left_col[w] += d[t];           // p divisible by w, excluding p=0
                split_pair[w] += pairv[t - 1]; // pair (t-1, t) split across rows
            }
        }
    }

    vector<ll> vals;
    vals.reserve(n);

    for (int w = 1; w <= n; w++) {
        ll red = 0;

        // 1) vertical non-zero adjacency
        red += vertical[w];

        // 2) left/right borders
        red += d[0];                 // p = 0 always on left border
        red += left_col[w];
        red += right_col[w];
        if (n % w != 0) red += d[n - 1]; // truncated last row extra right border

        // 3) top/bottom borders
        red += pref[w];
        red += pref[n] - pref[n - w];

        // 4) horizontal non-zero adjacency
        red += all_pairs - split_pair[w];

        vals.push_back(base - red);
    }

    nth_element(vals.begin(), vals.end() - k, vals.end());
    cout << vals[vals.size() - k] << '\n';
    return 0;
}