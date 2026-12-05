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

struct DSUTime {
    int n;
    vector<int> p, sz;
    vector<char> lead;      // component contains monkey 1
    vector<int> head, tail; // linked list of NOT-yet-assigned nodes in this component
    vector<int> nxt;        // nxt[node] in that list (0 = null)
    vector<int> *ans;       // external answers

    DSUTime(int n = 0) { init(n, nullptr); }

    void init(int n_, vector<int>* ans_) {
        n = n_;
        ans = ans_;
        p.resize(n + 1);
        sz.assign(n + 1, 1);
        lead.assign(n + 1, 0);
        head.assign(n + 1, 0);
        tail.assign(n + 1, 0);
        nxt.assign(n + 1, 0);

        for (int i = 1; i <= n; ++i) {
            p[i] = i;
            if (i == 1) {
                lead[i] = 1;
                head[i] = tail[i] = 0;  // leader component has empty pending list
            } else {
                lead[i] = 0;
                head[i] = tail[i] = i;  // each node starts as a pending singleton
                nxt[i] = 0;
            }
        }
    }

    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }

    void assign_list(int r, int t) {
        int cur = head[r];
        while (cur != 0) {
            (*ans)[cur] = t;
            int nx = nxt[cur];
            nxt[cur] = 0;
            cur = nx;
        }
        head[r] = tail[r] = 0;
    }

    void unite(int a, int b, int t) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return;

        if (sz[ra] < sz[rb]) swap(ra, rb);
        p[rb] = ra;
        sz[ra] += sz[rb];

        // merge pending lists (rb into ra)
        if (head[rb] != 0) {
            if (head[ra] == 0) {
                head[ra] = head[rb];
                tail[ra] = tail[rb];
            } else {
                nxt[tail[ra]] = head[rb];
                tail[ra] = tail[rb];
            }
            head[rb] = tail[rb] = 0;
        }

        lead[ra] = (lead[ra] | lead[rb]);

        // if now connected to leader, assign time to all pending nodes in this component
        if (lead[ra] && head[ra] != 0) {
            assign_list(ra, t);
        }
    }
};

int main() {
    FastScanner fs;
    int n, m;
    if (!fs.readInt(n)) return 0;
    fs.readInt(m);

    // to[u][0]=left target, to[u][1]=right target, -1 if empty
    vector<array<int,2>> to(n + 1);
    for (int i = 1; i <= n; ++i) {
        int l, r;
        fs.readInt(l); fs.readInt(r);
        to[i][0] = l;
        to[i][1] = r;
    }

    vector<array<char,2>> removed(n + 1);
    for (int i = 1; i <= n; ++i) removed[i][0] = removed[i][1] = 0;

    vector<int> opU(m), opSide(m), opV(m);
    for (int t = 0; t < m; ++t) {
        int p, h;
        fs.readInt(p); fs.readInt(h);
        int side = h - 1;
        opU[t] = p;
        opSide[t] = side;
        opV[t] = to[p][side];        // guaranteed not -1 by statement
        removed[p][side] = 1;        // this hand-edge is removed in forward
    }

    vector<int> ans(n + 1, -2);
    ans[1] = -1;

    DSUTime dsu;
    dsu.init(n, &ans);

    // Build the graph state AFTER all m releases (final state),
    // and assign -1 to everyone still connected to leader at that time.
    for (int u = 1; u <= n; ++u) {
        for (int side = 0; side < 2; ++side) {
            int v = to[u][side];
            if (v == -1) continue;
            if (removed[u][side]) continue; // removed during the m seconds -> not present at final
            dsu.unite(u, v, -1);
        }
    }

    // Process releases backwards: reverse of "release" is "add that edge back".
    // If a component becomes connected to leader when adding back edge at time t,
    // then in forward it started falling at second t.
    for (int t = m - 1; t >= 0; --t) {
        int u = opU[t];
        int v = opV[t];
        dsu.unite(u, v, t);
    }

    // Output answers
    // (ans[i] should be -1 or in [0..m-1])
    string out;
    out.reserve((size_t)n * 4);
    for (int i = 1; i <= n; ++i) {
        if (ans[i] == -2) ans[i] = -1; // safety (shouldn't happen with valid input)
        out += to_string(ans[i]);
        out += '\n';
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
