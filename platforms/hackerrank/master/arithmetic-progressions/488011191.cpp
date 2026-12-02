#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long MOD = 1000003LL;
    int n;
    if (!(cin >> n)) {
        return 0;
    }
    vector<long long> dval(n + 1, 1);
    vector<long long> pval(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long ai;
        long long di;
        long long pi;
        cin >> ai >> di >> pi;
        dval[i] = di;
        pval[i] = pi;
    }
    struct SegTree {
        int n;
        long long mod;
        vector<long long> sumP;
        vector<long long> prod;
        vector<long long> prodBase;
        vector<long long> lazy;
        SegTree() {
        }
        SegTree(const vector<long long>& dval, const vector<long long>& pval, long long mod_) : mod(mod_) {
            n = (int)dval.size() - 1;
            sumP.assign(4 * n + 4, 0);
            prod.assign(4 * n + 4, 1);
            prodBase.assign(4 * n + 4, 1);
            lazy.assign(4 * n + 4, 0);
            build(1, 1, n, dval, pval);
        }
        long long modPow(long long base, long long exp) {
            long long res = 1;
            base %= mod;
            long long e = exp % (mod - 1);
            while (e > 0) {
                if (e & 1LL) {
                    res = res * base % mod;
                }
                base = base * base % mod;
                e >>= 1LL;
            }
            return res;
        }
        void build(int node, int l, int r, const vector<long long>& dval, const vector<long long>& pval) {
            if (l == r) {
                sumP[node] = pval[l];
                prodBase[node] = dval[l] % mod;
                prod[node] = modPow(dval[l], pval[l]);
                return;
            }
            int mid = (l + r) / 2;
            build(node * 2, l, mid, dval, pval);
            build(node * 2 + 1, mid + 1, r, dval, pval);
            pull(node);
        }
        void pull(int node) {
            sumP[node] = sumP[node * 2] + sumP[node * 2 + 1];
            prod[node] = prod[node * 2] * prod[node * 2 + 1] % mod;
            prodBase[node] = prodBase[node * 2] * prodBase[node * 2 + 1] % mod;
        }
        void apply(int node, int l, int r, long long v) {
            sumP[node] += v * (r - l + 1);
            prod[node] = prod[node] * modPow(prodBase[node], v) % mod;
            lazy[node] += v;
        }
        void push(int node, int l, int r) {
            if (lazy[node] != 0 && l != r) {
                int mid = (l + r) / 2;
                apply(node * 2, l, mid, lazy[node]);
                apply(node * 2 + 1, mid + 1, r, lazy[node]);
            }
            lazy[node] = 0;
        }
        void update(int node, int l, int r, int ql, int qr, long long v) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                apply(node, l, r, v);
                return;
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            update(node * 2, l, mid, ql, qr, v);
            update(node * 2 + 1, mid + 1, r, ql, qr, v);
            pull(node);
        }
        void update(int l, int r, long long v) {
            update(1, 1, n, l, r, v);
        }
        pair<long long, long long> query(int node, int l, int r, int ql, int qr) {
            if (qr < l || r < ql) {
                return make_pair(0LL, 1LL);
            }
            if (ql <= l && r <= qr) {
                return make_pair(sumP[node], prod[node]);
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            pair<long long, long long> left = query(node * 2, l, mid, ql, qr);
            pair<long long, long long> right = query(node * 2 + 1, mid + 1, r, ql, qr);
            return make_pair(left.first + right.first, left.second * right.second % mod);
        }
        pair<long long, long long> query(int l, int r) {
            return query(1, 1, n, l, r);
        }
    };
    SegTree seg(dval, pval, MOD);
    vector<long long> fact(MOD, 1);
    for (long long i = 1; i < MOD; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    int q;
    cin >> q;
    for (int i = 0; i < q; ++i) {
        int type;
        cin >> type;
        if (type == 1) {
            int l;
            int r;
            long long v;
            cin >> l >> r >> v;
            if (l > r) {
                swap(l, r);
            }
            seg.update(l, r, v);
        } else {
            int l;
            int r;
            cin >> l >> r;
            if (l > r) {
                swap(l, r);
            }
            pair<long long, long long> res = seg.query(l, r);
            long long K = res.first;
            long long V = 0;
            if (K < MOD) {
                V = fact[K] * res.second % MOD;
            }
            cout << K << ' ' << V << '\n';
        }
    }    return 0;
}
