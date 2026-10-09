#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN = 3000;
constexpr int MOD = 1'000'000'007;

inline void add(int &x, int y) {
    x += y;
    if (x >= MOD) x -= MOD;
}

int n;
string s;

int cnt[MAXN + 10];
vector<int> child[MAXN + 10];

int f[4][MAXN + 10][MAXN + 10];
int g[4][MAXN + 10][MAXN + 10];
int depth[MAXN + 10];

bool haveForced1[MAXN + 10];
bool upChain[MAXN + 10];

void mergeDP(int u, int us, int v, int vs,
             int *nf, int *ng) {
    for (int i = 0; i <= depth[u]; ++i) {
        for (int j = 0; j <= depth[v]; ++j) {
            add(nf[max(i, j)],
                1LL * f[us][u][i] * f[vs][v][j] % MOD);

            if (j > i) {
                add(ng[j],
                    1LL * f[us][u][i] * g[vs][v][j] % MOD);
            }

            if (j < i - 1) {
                add(ng[i],
                    1LL * g[us][u][i] * f[vs][v][j] % MOD);
            }
        }
    }
}

void dfs(int u) {
    depth[u] = 0;
    haveForced1[u] = false;
    upChain[u] = false;
    f[0][u][0] = 1;

    bool haveEarlierUpChain = false;

    for (int childIdx = 0; childIdx < cnt[u]; ++childIdx) {
        int v = child[u][childIdx];
        dfs(v);

        int newDepth = max(depth[u], depth[v]);

        static int nextF[4][MAXN + 10];
        static int nextG[4][MAXN + 10];

        for (int state = 0; state < 4; ++state) {
            for (int j = 0; j <= newDepth; ++j) {
                nextF[state][j] = 0;
                nextG[state][j] = 0;
            }
        }

        mergeDP(u, 0, v, 0, nextF[0], nextG[0]);
        mergeDP(u, 3, v, 1, nextF[3], nextG[3]);

        if (s[v] == '1') {
            mergeDP(u, 3, v, 1, nextF[2], nextG[2]);
        } else {
            mergeDP(u, 2, v, 1, nextF[2], nextG[2]);
        }

        bool haveForced0 = false;

        for (int i = childIdx + 1; i < cnt[u]; ++i) {
            if (s[child[u][i]] == '0') {
                haveForced0 = true;
                break;
            }
        }

        if (!haveForced1[u] && !haveForced0 && upChain[v]) {
            if (haveEarlierUpChain) {
                for (int i = 0; i <= newDepth; ++i) {
                    add(nextF[2][i], f[2][v][i]);
                    add(nextG[2][i], g[2][v][i]);

                    add(nextF[3][i], f[2][v][i]);
                    add(nextG[3][i], g[2][v][i]);
                }

                for (int i = 0; i <= newDepth; ++i) {
                    add(nextF[2][i], f[1][v][i]);
                    add(nextG[2][i], g[1][v][i]);

                    add(nextF[3][i], f[1][v][i]);
                    add(nextG[3][i], g[1][v][i]);
                }
            } else {
                haveEarlierUpChain = true;

                for (int i = 0; i <= newDepth; ++i) {
                    add(nextF[2][i], f[2][v][i]);
                    add(nextG[2][i], g[2][v][i]);

                    add(nextF[3][i], f[3][v][i]);
                    add(nextG[3][i], g[3][v][i]);
                }

                if (s[v] == '?') {
                    for (int i = 0; i <= newDepth; ++i) {
                        add(nextF[2][i], f[1][v][i]);
                        add(nextG[2][i], g[1][v][i]);
                    }
                }
            }
        }

        haveForced1[u] =
            haveForced1[u] || haveForced1[v];

        depth[u] = newDepth;

        for (int state = 0; state < 4; ++state) {
            for (int j = 0; j <= depth[u]; ++j) {
                f[state][u][j] = nextF[state][j];
                g[state][u][j] = nextG[state][j];
            }
        }
    }

    if (s[u] == '0') {
        upChain[u] = haveEarlierUpChain;
    } else if (s[u] == '1') {
        upChain[u] = true;
        haveForced1[u] = true;

        ++depth[u];

        for (int i = depth[u]; i >= 1; --i) {
            f[0][u][i] = f[1][u][i] = f[0][u][i - 1];
            g[0][u][i] = g[1][u][i] = g[0][u][i - 1];
        }

        f[0][u][0] = f[1][u][0] = 0;
        g[0][u][0] = g[1][u][0] = 0;

        int tmp = 0;

        for (int i = 0; i <= depth[u]; ++i) {
            add(tmp, f[2][u][i]);
            add(tmp, MOD - g[2][u][i]);
        }

        add(g[0][u][2], tmp);
        add(g[1][u][2], tmp);

        for (int i = 0; i <= depth[u]; ++i) {
            f[2][u][i] = f[3][u][i] = 0;
            g[2][u][i] = g[3][u][i] = 0;
        }
    } else {
        upChain[u] = true;

        ++depth[u];

        for (int i = depth[u]; i >= 1; --i) {
            f[1][u][i] = f[0][u][i - 1];
            add(f[0][u][i], f[0][u][i - 1]);

            g[1][u][i] = g[0][u][i - 1];
            add(g[0][u][i], g[0][u][i - 1]);
        }

        int tmp = 0;

        for (int i = 0; i <= depth[u]; ++i) {
            add(tmp, f[2][u][i]);
            add(tmp, MOD - g[2][u][i]);
        }

        add(g[0][u][2], tmp);
        add(g[1][u][2], tmp);

        for (int i = 0; i <= depth[u]; ++i) {
            f[3][u][i] = f[2][u][i];
            g[3][u][i] = g[2][u][i];
        }
    }
}

void solve() {
    cin >> n >> s;
    s = " 1" + s;

    for (int i = 1; i <= n; ++i) {
        cin >> cnt[i];
        child[i].resize(cnt[i]);

        for (int j = 0; j < cnt[i]; ++j) {
            cin >> child[i][j];
        }
    }

    for (int state = 0; state < 4; ++state) {
        for (int u = 1; u <= n; ++u) {
            for (int j = 0; j <= n; ++j) {
                f[state][u][j] = 0;
                g[state][u][j] = 0;
            }
        }
    }

    dfs(1);

    int ans = 0;

    for (int i = 0; i <= n; ++i) {
        add(ans, f[0][1][i]);
        add(ans, MOD - g[0][1][i]);
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        solve();
    }

    return 0;
}