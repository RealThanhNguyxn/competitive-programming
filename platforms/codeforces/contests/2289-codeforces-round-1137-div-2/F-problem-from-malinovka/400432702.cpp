#include <iostream>
#include <vector>
#include <cmath>
#include <numeric>

using namespace std;

const int MAXN = 1000005;
const int MAXS = 1005;
const int MAXE = 5500005;

int spf[MAXN];
bool is_sqfree[MAXN];
int f[MAXN];
int head[MAXN];
int nxt[MAXE];
int to[MAXE];
int mark[MAXS];
vector<int> adj[MAXS];
vector<int> adj_f[MAXS];

void init() {
    spf[1] = 1;
    is_sqfree[1] = true;
    for (int i = 2; i < MAXN; ++i) {
        if (!spf[i]) {
            spf[i] = i;
            if (1LL * i * i < MAXN) {
                for (int j = i * i; j < MAXN; j += i) {
                    if (!spf[j]) spf[j] = i;
                }
            }
        }
    }
    for (int i = 2; i < MAXN; ++i) {
        int p = spf[i];
        int prev = i / p;
        is_sqfree[i] = is_sqfree[prev] && (prev % p != 0);
    }
    for (int b = 2; b < MAXS; ++b) {
        if (!is_sqfree[b]) continue;
        for (int a = 1; a < b; ++a) {
            if (is_sqfree[a] && gcd(a, b) == 1) {
                adj[b].push_back(a);
            }
        }
    }
}

void solve() {
    int n;
    if (!(cin >> n)) return;

    int S = static_cast<int>(sqrt(n));
    while (1LL * (S + 1) * (S + 1) <= n) ++S;
    while (1LL * S * S > n) --S;

    for (int v = 1; v <= S; ++v) {
        int l = n / ((v + 1) * (v + 1)) + 1;
        int r = n / (v * v);
        for (int k = l; k <= r; ++k) {
            f[k] = v;
        }
    }

    for (int b = 2; b <= S; ++b) {
        if (!is_sqfree[b]) continue;
        int sz = static_cast<int>(adj[b].size());
        adj_f[b].resize(sz);
        for (int i = 0; i < sz; ++i) {
            adj_f[b][i] = f[adj[b][i] * b];
        }
    }

    int ecnt = 0;
    for (int m = 2; m <= n; ++m) {
        if (!is_sqfree[m]) continue;
        int pf[8], pcnt = 0, tmp = m;
        while (tmp > 1) {
            pf[pcnt++] = spf[tmp];
            tmp /= spf[tmp];
        }
        int divs[128], dcnt = 1;
        divs[0] = 1;
        for (int i = 0; i < pcnt; ++i) {
            int p = pf[i], cur = dcnt;
            for (int j = 0; j < cur; ++j) {
                int nd = divs[j] * p;
                if (1LL * nd * nd < m) {
                    divs[dcnt++] = nd;
                }
            }
        }
        for (int j = 0; j < dcnt; ++j) {
            int b = divs[j];
            int c = m / b;
            to[++ecnt] = b;
            nxt[ecnt] = head[c];
            head[c] = ecnt;
        }
    }

    long long ans = 1LL * f[1] * f[1] * f[1];
    long long case2 = 0;
    for (int c = 2; c <= n; ++c) {
        if (is_sqfree[c]) {
            case2 += 1LL * f[c] * f[c];
        }
    }
    ans += 3LL * f[1] * case2;

    long long case3 = 0;
    int nb[MAXS];
    for (int c = 2; c <= n; ++c) {
        if (!head[c]) continue;
        int nbc = 0;
        for (int e = head[c]; e; e = nxt[e]) {
            int b = to[e];
            nb[nbc++] = b;
            mark[b] = f[b * c];
        }
        for (int idx = 0; idx < nbc; ++idx) {
            int b = nb[idx];
            const int* na = adj[b].data();
            const int* fa = adj_f[b].data();
            int sz = static_cast<int>(adj[b].size());
            int s = 0;
            for (int i = 0; i < sz; ++i) {
                s += fa[i] * mark[na[i]];
            }
            case3 += 1LL * s * mark[b];
        }
        for (int idx = 0; idx < nbc; ++idx) {
            mark[nb[idx]] = 0;
        }
        head[c] = 0;
    }

    ans += 6LL * case3;
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    init();
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}