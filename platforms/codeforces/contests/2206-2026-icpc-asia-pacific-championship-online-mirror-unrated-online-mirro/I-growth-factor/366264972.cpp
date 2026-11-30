#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int LOG = 19; // enough for M <= 2e5

inline void addmod(int &x, long long v) {
    x = (x + v) % MOD;
    if (x < 0) x += MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // Make a nondecreasing by suffix minima
    for (int i = n - 1; i >= 1; --i) {
        a[i] = min(a[i], a[i + 1]);
    }

    int M = a[n];

    // left[v] = first index i such that a[i] >= v
    vector<int> left(M + 1);
    int ptr = 1;
    for (int v = 1; v <= M; ++v) {
        while (ptr <= n && a[ptr] < v) ++ptr;
        left[v] = ptr; // for v <= M, ptr will be in [1..n]
    }

    // Precompute C(i, k) for 0 <= i <= n, 0 <= k <= LOG
    vector<array<int, LOG + 1>> C(n + 1);
    C[0][0] = 1;
    for (int i = 1; i <= n; ++i) {
        C[i][0] = 1;
        for (int k = 1; k <= LOG; ++k) {
            C[i][k] = C[i - 1][k];
            addmod(C[i][k], C[i - 1][k - 1]);
        }
    }

    // D[v][k] coefficient of C(l, k) in f_v(l)
    vector<array<int, LOG + 1>> D(M + 1);

    // Base: all positions are v
    for (int v = 1; v <= min(M, a[1]); ++v) {
        D[v][0] = 1;
    }

    // Process transitions u -> v where u is a proper divisor of v
    for (int u = 1; u <= M; ++u) {
        bool any = false;
        for (int k = 0; k <= LOG; ++k) {
            if (D[u][k] != 0) {
                any = true;
                break;
            }
        }
        if (!any) continue;

        for (int v = u + u; v <= M; v += u) {
            int L = max({1, left[u], left[v] - 1});

            for (int k = 0; k < LOG; ++k) {
                int cur = D[u][k];
                if (cur == 0) continue;

                // + cur * C(l, k+1)
                addmod(D[v][k + 1], cur);

                // - cur * C(L, k+1)
                addmod(D[v][0], -1LL * cur * C[L][k + 1] % MOD);
            }
        }
    }

    // Answer = sum_v f_v(n)
    int ans = 0;
    for (int v = 1; v <= M; ++v) {
        long long ways = 0;
        for (int k = 0; k <= LOG; ++k) {
            ways += 1LL * D[v][k] * C[n][k];
            if (ways >= (1LL << 62)) ways %= MOD;
        }
        addmod(ans, ways % MOD);
    }

    cout << ans << '\n';
    return 0;
}