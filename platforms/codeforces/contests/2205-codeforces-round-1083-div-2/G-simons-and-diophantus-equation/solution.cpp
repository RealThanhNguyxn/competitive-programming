#include <bits/stdc++.h>
using namespace std;

static const int MAXM = 300000;
static const int LIM = 2 * MAXM;          // 600000
static const int B = 19;                 // since 2*m < 2^20
static const int MAXNODE = (1 << 21) + 5; // enough for full trie depth 20

int mu[LIM + 1];
int ch[MAXNODE][2], parentNode[MAXNODE], sz[MAXNODE];
int cntNode[MAXNODE];
long long sumNode[MAXNODE];
long long fVal[LIM + 1];

void mobius_sieve() {
    static int primes[LIM + 1];
    static bool comp[LIM + 1];
    int pcnt = 0;
    mu[1] = 1;
    for (int i = 2; i <= LIM; i++) mu[i] = 0;
    for (int i = 2; i <= LIM; i++) comp[i] = false;

    for (int i = 2; i <= LIM; i++) {
        if (!comp[i]) {
            primes[++pcnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= pcnt; j++) {
            long long v = 1LL * i * primes[j];
            if (v > LIM) break;
            comp[v] = true;
            if (i % primes[j] == 0) {
                mu[v] = 0;
                break;
            } else {
                mu[v] = -mu[i];
            }
        }
    }
}

long long count_xor_leq(int x, int m) {
    long long res = 0;
    int node = 1;
    for (int bit = B; bit >= 0; --bit) {
        if (!node) break;
        int xb = (x >> bit) & 1;
        int mb = (m >> bit) & 1;
        if (mb) {
            int u = ch[node][xb];        // xor-bit 0 => take all here
            if (u) res += sz[u];
            node = ch[node][xb ^ 1];     // continue with xor-bit 1
        } else {
            node = ch[node][xb];
        }
    }
    if (node) res += sz[node];
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    mobius_sieve();

    int T;
    cin >> T;

    int lastNodes = 1; // nodes used in previous test
    while (T--) {
        int n, m;
        cin >> n >> m;
        int maxV = 2 * m;

        // reset trie-related arrays for nodes used last test
        for (int i = 0; i <= lastNodes; i++) {
            ch[i][0] = ch[i][1] = 0;
            parentNode[i] = 0;
            sz[i] = 0;
            cntNode[i] = 0;
            sumNode[i] = 0;
        }

        // build trie containing all numbers 0..m (each exactly once)
        int nodes = 1; // root = 1
        for (int v = 0; v <= m; v++) {
            int node = 1;
            for (int bit = B; bit >= 0; --bit) {
                int b = (v >> bit) & 1;
                if (!ch[node][b]) {
                    ch[node][b] = ++nodes;
                    parentNode[ch[node][b]] = node;
                }
                node = ch[node][b];
            }
            while (node) {
                sz[node]++;
                node = parentNode[node];
            }
        }
        lastNodes = nodes;

        // compute f(T) for T = 1..2m (main part ignores p=0 or q=0)
        for (int Tval = 1; Tval <= maxV; Tval++) {
            fVal[Tval] = 0;
            int maxD = maxV / Tval;

            // add all sets for each x = d*T
            for (int d = 1; d <= maxD; d++) {
                int x = d * Tval;
                int nw = 1, bg = 0;
                int v = x ^ m;

                for (int bit = B; bit >= 0; --bit) {
                    int xb = (v >> bit) & 1;
                    if ((m >> bit) & 1) {
                        int u = ch[nw][xb ^ 1];
                        if (u) {
                            ++cntNode[u];
                            sumNode[u] += sz[u];
                        }
                    }
                    if (!ch[nw][xb]) { bg = bit + 1; break; }
                    nw = ch[nw][xb];
                }

                long long num = 0;
                if (!bg) {
                    ++cntNode[nw];
                    ++sumNode[nw];
                    ++num;
                }

                for (int bit = bg; bit <= B; ++bit) {
                    nw = parentNode[nw];
                    int xb = (v >> bit) & 1;
                    if ((m >> bit) & 1) {
                        int u = ch[nw][xb ^ 1];
                        if (u) num += sz[u];
                    }
                    sumNode[nw] += num;
                }
            }

            // query intersections -> accumulate f(T)
            for (int d = 1; d <= maxD; d++) {
                int x = d * Tval;
                int nw = 1;
                int v = x ^ m;
                long long num = 0;

                for (int bit = B; bit >= 0; --bit) {
                    int xb = (v >> bit) & 1;
                    num += cntNode[nw];
                    if ((m >> bit) & 1) {
                        int u = ch[nw][xb ^ 1];
                        if (u) fVal[Tval] += sumNode[u] + num * 1LL * sz[u];
                    }
                    nw = ch[nw][xb];
                    if (!nw) break;
                }
                if (nw) fVal[Tval] += sumNode[nw] + num * 1LL * sz[nw];
            }

            // clear cnt/sum touched by this T (same traversal)
            for (int d = 1; d <= maxD; d++) {
                int x = d * Tval;
                int nw = 1;
                int v = x ^ m;

                for (int bit = B; bit >= 0; --bit) {
                    int xb = (v >> bit) & 1;
                    int u = ch[nw][xb ^ 1];
                    cntNode[nw] = 0; sumNode[nw] = 0;
                    cntNode[u]  = 0; sumNode[u]  = 0;
                    nw = ch[nw][xb];
                }
                if (nw) { cntNode[nw] = 0; sumNode[nw] = 0; }
            }
        }

        // Möbius sum: ans += sum_{d|n} sum_{j} mu[j] * f(j*d)
        long long ans = 0;
        for (int d = 1; d <= maxV; d++) {
            if (n % d) continue;
            int maxJ = maxV / d;
            for (int j = 1; j <= maxJ; j++) {
                ans += 1LL * mu[j] * fVal[j * d];
            }
        }

        // add corner cases: i==j or j==k  (one xor = 0, other must | n)
        for (int g = 1; g <= maxV; g++) {
            if (n % g) continue;
            ans += 2LL * count_xor_leq(g, m);
        }

        cout << ans << '\n';
    }

    return 0;
}