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

        long long sign = 1;
        if (c == '-') { sign = -1; c = read(); }

        long long val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = read();
        }
        out = (T)(val * sign);
        return true;
    }
};

struct Edge {
    int to;
    int next;
    long long w;
};

int main() {
    FastScanner fs;
    int n, m, d;
    if (!fs.readInt(n)) return 0;
    fs.readInt(m);
    fs.readInt(d);

    vector<int> head(n + 1, -1);
    vector<Edge> edges;
    edges.reserve(m);
    vector<long long> vals;
    vals.reserve(m);

    auto add_edge = [&](int u, int v, long long w) {
        edges.push_back({v, head[u], w});
        head[u] = (int)edges.size() - 1;
    };

    for (int i = 0; i < m; ++i) {
        int a, b;
        long long c;
        fs.readInt(a); fs.readInt(b); fs.readInt(c);
        add_edge(a, b, c);
        vals.push_back(c);
    }

    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    const int INF = 1e9;

    auto run = [&](long long T, bool keep_parent, vector<int>* parent_out) -> int {
        vector<int> dist(n + 1, INF);
        vector<int> parent(n + 1, -1);
        dist[1] = 0;

        for (int u = 1; u <= n; ++u) {
            if (dist[u] == INF) continue;
            for (int ei = head[u]; ei != -1; ei = edges[ei].next) {
                int v = edges[ei].to;
                long long w = edges[ei].w;
                if (w > T) continue;
                int nd = dist[u] + 1;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    if (keep_parent) parent[v] = u;
                }
            }
        }
        if (keep_parent && parent_out) *parent_out = std::move(parent);
        return dist[n];
    };

    // Check existence of ANY path within d edges (no restriction on max edge)
    // Use a very large T to allow all edges.
    if (run((long long)4e18, false, nullptr) > d) {
        cout << -1 << "\n";
        return 0;
    }

    // Binary search minimal T among existing edge weights
    int lo = 0, hi = (int)vals.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (run(vals[mid], false, nullptr) <= d) hi = mid;
        else lo = mid + 1;
    }

    vector<int> parent;
    run(vals[lo], true, &parent);

    // Reconstruct path from n back to 1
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
