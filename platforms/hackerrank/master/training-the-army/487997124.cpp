#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, T;
    if (!(cin >> N >> T)) {
        return 0;
    }
    vector<int> C(N);
    for (int i = 0; i < N; i++) {
        cin >> C[i];
    }
    vector<vector<int>> wizA(T);
    vector<vector<int>> wizB(T);
    for (int w = 0; w < T; w++) {
        int la;
        cin >> la;
        wizA[w].resize(la);
        for (int i = 0; i < la; i++) {
            cin >> wizA[w][i];
            wizA[w][i]--;
        }
        int lb;
        cin >> lb;
        wizB[w].resize(lb);
        for (int i = 0; i < lb; i++) {
            cin >> wizB[w][i];
            wizB[w][i]--;
        }
    }
    struct Dinic {
        struct Edge {
            int to;
            int rev;
            int cap;
        };
        int n;
        int src;
        int snk;
        vector<vector<Edge>> g;
        vector<int> level;
        vector<int> it;
        Dinic(int n_, int src_, int snk_) : n(n_), src(src_), snk(snk_) {
            g.assign(n, vector<Edge>());
            level.assign(n, -1);
            it.assign(n, 0);
        }
        void addEdge(int u, int v, int cap) {
            Edge a;
            a.to = v;
            a.rev = (int)g[v].size();
            a.cap = cap;
            Edge b;
            b.to = u;
            b.rev = (int)g[u].size();
            b.cap = 0;
            g[u].push_back(a);
            g[v].push_back(b);
        }
        bool bfs() {
            fill(level.begin(), level.end(), -1);
            vector<int> q;
            q.push_back(src);
            level[src] = 0;
            size_t head = 0;
            while (head < q.size()) {
                int u = q[head];
                head++;
                for (size_t i = 0; i < g[u].size(); i++) {
                    Edge &e = g[u][i];
                    if (e.cap > 0 && level[e.to] < 0) {
                        level[e.to] = level[u] + 1;
                        q.push_back(e.to);
                    }
                }
            }
            return level[snk] >= 0;
        }
        int dfs(int u, int f) {
            if (u == snk) {
                return f;
            }
            for (int &i = it[u]; i < (int)g[u].size(); i++) {
                Edge &e = g[u][i];
                if (e.cap > 0 && level[e.to] == level[u] + 1) {
                    int d = dfs(e.to, min(f, e.cap));
                    if (d > 0) {
                        e.cap -= d;
                        g[e.to][e.rev].cap += d;
                        return d;
                    }
                }
            }
            return 0;
        }
        int maxflow() {
            const int INF = 1000000000;
            int flow = 0;
            while (bfs()) {
                fill(it.begin(), it.end(), 0);
                int f;
                while ((f = dfs(src, INF)) > 0) {
                    flow += f;
                }
            }
            return flow;
        }
    };
    int SRC = N + T;
    int SNK = N + T + 1;
    Dinic dinic(N + T + 2, SRC, SNK);
    for (int i = 0; i < N; i++) {
        if (C[i] > 0) {
            dinic.addEdge(SRC, i, C[i]);
        }
        dinic.addEdge(i, SNK, 1);
    }
    for (int w = 0; w < T; w++) {
        int wnode = N + w;
        for (size_t i = 0; i < wizA[w].size(); i++) {
            dinic.addEdge(wizA[w][i], wnode, 1);
        }
        for (size_t i = 0; i < wizB[w].size(); i++) {
            dinic.addEdge(wnode, wizB[w][i], 1);
        }
    }
    cout << dinic.maxflow() << "\n";   
    return 0;
}
