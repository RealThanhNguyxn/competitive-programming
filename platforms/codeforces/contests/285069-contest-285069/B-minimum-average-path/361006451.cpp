#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    unsigned char buf[BUFSIZE];

    inline int read() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return EOF;
        }
        return buf[idx++];
    }

    template <class T>
    bool readInt(T &out) {
        int c = read();
        while (c <= ' ' && c != EOF) c = read();
        if (c == EOF) return false;

        T sign = 1;
        if (c == '-') { sign = -1; c = read(); }

        T val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = read();
        }
        out = val * sign;
        return true;
    }
};

struct Edge {
    int to;
    int w;
    int next;
};

int main() {
    FastScanner fs;
    int n, m;
    if (!fs.readInt(n)) return 0;
    fs.readInt(m);

    vector<int> head(n + 1, -1);
    vector<Edge> edges;
    edges.reserve(m);

    auto add_edge = [&](int u, int v, int w) {
        edges.push_back({v, w, head[u]});
        head[u] = (int)edges.size() - 1;
    };

    for (int i = 0; i < m; ++i) {
        int a, b, c;
        fs.readInt(a); fs.readInt(b); fs.readInt(c);
        add_edge(a, b, c);
    }

    const long double INF = 1e100L;

    auto check = [&](long double x) -> bool {
        vector<long double> dist(n + 1, INF);
        dist[1] = 0;
        for (int u = 1; u <= n; ++u) {
            if (dist[u] >= INF / 2) continue;
            for (int ei = head[u]; ei != -1; ei = edges[ei].next) {
                int v = edges[ei].to;
                long double nd = dist[u] + ((long double)edges[ei].w - x);
                if (nd < dist[v]) dist[v] = nd;
            }
        }
        return dist[n] <= 0.0L;
    };

    long double lo = 0.0L, hi = 100.0L;
    for (int it = 0; it < 80; ++it) {
        long double mid = (lo + hi) / 2.0L;
        if (check(mid)) hi = mid;
        else lo = mid;
    }

    long double x = hi + 1e-12L;

    vector<long double> dist(n + 1, INF);
    vector<int> parent(n + 1, -1);
    dist[1] = 0;

    for (int u = 1; u <= n; ++u) {
        if (dist[u] >= INF / 2) continue;
        for (int ei = head[u]; ei != -1; ei = edges[ei].next) {
            int v = edges[ei].to;
            long double nd = dist[u] + ((long double)edges[ei].w - x);
            if (nd + 1e-18L < dist[v]) {
                dist[v] = nd;
                parent[v] = u;
            }
        }
    }

    vector<int> path;
    int cur = n;
    while (cur != -1) {
        path.push_back(cur);
        if (cur == 1) break;
        cur = parent[cur];
    }
    reverse(path.begin(), path.end());

    int k = (int)path.size() - 1;
    cout << k << "\n";
    for (int i = 0; i < (int)path.size(); ++i) {
        cout << path[i] << (i + 1 == (int)path.size() ? '\n' : ' ');
    }
    return 0;
}
