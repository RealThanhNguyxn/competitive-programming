#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 998244353;
const int MAXF = 1000000 + 300000 + 10;

ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

vector<ll> fact(MAXF), ifact(MAXF), invv(MAXF);

ll C(long long n, long long r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * ifact[r] % MOD * ifact[n - r] % MOD;
}

struct Node {
    int len = 0;
    int cnt = 0;       // number of -1
    ll sumRaw = 0;     // real fixed sum, for comparing with m

    ll sum = 0;        // fixed sum modulo MOD
    ll sumA = 0;       // Σ A_i
    ll sumT = 0;       // Σ T_i
    ll sumA2 = 0;      // Σ A_i^2
    ll sumAT = 0;      // Σ A_i * T_i
    ll sumT2 = 0;      // Σ T_i^2
};

Node mergeNode(const Node& L, const Node& R) {
    if (L.len == 0) return R;
    if (R.len == 0) return L;

    Node res;

    res.len = L.len + R.len;
    res.cnt = L.cnt + R.cnt;
    res.sumRaw = L.sumRaw + R.sumRaw;
    res.sum = (L.sum + R.sum) % MOD;

    ll lsum = L.sum;
    ll lcnt = L.cnt % MOD;
    ll rlen = R.len % MOD;

    res.sumA = (L.sumA + R.sumA + rlen * lsum) % MOD;

    res.sumT = (L.sumT + R.sumT + rlen * lcnt) % MOD;

    res.sumA2 = (
        L.sumA2 + R.sumA2
        + 2 * lsum % MOD * R.sumA
        + rlen * lsum % MOD * lsum
    ) % MOD;

    res.sumAT = (
        L.sumAT + R.sumAT
        + lsum * R.sumT
        + lcnt * R.sumA
        + rlen * lsum % MOD * lcnt
    ) % MOD;

    res.sumT2 = (
        L.sumT2 + R.sumT2
        + 2 * lcnt % MOD * R.sumT
        + rlen * lcnt % MOD * lcnt
    ) % MOD;

    return res;
}

Node makeLeaf(ll v) {
    Node nd;
    nd.len = 1;

    if (v == -1) {
        nd.cnt = 1;
        nd.sumT = 1;
        nd.sumT2 = 1;
    } else {
        ll x = v % MOD;
        nd.sumRaw = v;
        nd.sum = x;
        nd.sumA = x;
        nd.sumA2 = x * x % MOD;
    }

    return nd;
}

struct SegTree {
    int n, sz;
    vector<Node> st;

    SegTree(const vector<ll>& a) {
        n = a.size();
        sz = 1;
        while (sz < n) sz <<= 1;

        st.assign(2 * sz, Node());

        for (int i = 0; i < n; i++) {
            st[sz + i] = makeLeaf(a[i]);
        }

        for (int i = sz - 1; i >= 1; i--) {
            st[i] = mergeNode(st[i << 1], st[i << 1 | 1]);
        }
    }

    void update(int pos, ll val) {
        int p = sz + pos;
        st[p] = makeLeaf(val);

        for (p >>= 1; p >= 1; p >>= 1) {
            st[p] = mergeNode(st[p << 1], st[p << 1 | 1]);
            if (p == 1) break;
        }
    }

    Node query(int l, int r) {
        l += sz;
        r += sz;

        Node left, right;

        while (l <= r) {
            if (l & 1) {
                left = mergeNode(left, st[l]);
                l++;
            }

            if (!(r & 1)) {
                right = mergeNode(st[r], right);
                r--;
            }

            l >>= 1;
            r >>= 1;
        }

        return mergeNode(left, right);
    }
};

ll answerQuery(const Node& nd, ll m) {
    if (nd.sumRaw > m) return 0;

    ll N = m - nd.sumRaw;
    int k = nd.cnt;

    if (k == 0) {
        return N == 0 ? nd.sumA2 : 0;
    }

    ll ways = C(N + k - 1, k - 1);

    ll Nm = N % MOD;

    ll e1 = Nm * invv[k] % MOD;
    ll e2 = Nm * ((N - 1) % MOD + MOD) % MOD;
    e2 = e2 * invv[k] % MOD * invv[k + 1] % MOD;

    ll inside = nd.sumA2;
    inside = (inside + 2 * e1 % MOD * nd.sumAT) % MOD;
    inside = (inside + (e1 + e2) % MOD * nd.sumT) % MOD;
    inside = (inside + e2 * nd.sumT2) % MOD;

    return ways * inside % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i < MAXF; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    ifact[MAXF - 1] = modpow(fact[MAXF - 1], MOD - 2);
    for (int i = MAXF - 2; i >= 0; i--) {
        ifact[i] = ifact[i + 1] * (i + 1) % MOD;
    }

    invv[1] = 1;
    for (int i = 2; i < MAXF; i++) {
        invv[i] = (MOD - MOD / i * invv[MOD % i] % MOD) % MOD;
    }

    int T;
    cin >> T;

    while (T--) {
        int n, q;
        cin >> n >> q;

        vector<ll> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        SegTree seg(a);

        while (q--) {
            int op;
            cin >> op;

            if (op == 1) {
                int p;
                ll v;
                cin >> p >> v;
                --p;
                seg.update(p, v);
            } else {
                int l, r;
                ll m;
                cin >> l >> r >> m;
                --l;
                --r;

                Node nd = seg.query(l, r);
                cout << answerQuery(nd, m) << '\n';
            }
        }
    }

    return 0;
}