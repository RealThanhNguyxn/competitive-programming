#include <bits/stdc++.h>
using namespace std;

struct FastInput {
    static const int BUFSZ = 1 << 20;
    int idx = 0, size = 0;
    char buf[BUFSZ];

    inline char read() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSZ, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    bool readInt(int &out) {
        char c;
        do { c = read(); if (!c) return false; } while (c <= ' ');
        int sign = 1;
        if (c == '-') { sign = -1; c = read(); }
        long long val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = read();
        }
        out = (int)(val * sign);
        return true;
    }

    bool readString(string &s) {
        char c;
        do { c = read(); if (!c) return false; } while (c <= ' ');
        s.clear();
        while (c > ' ') {
            s.push_back(c);
            c = read();
        }
        return true;
    }
};

struct BIT {
    int n;
    vector<long long> bit;
    BIT() : n(0) {}
    BIT(int n_) { init(n_); }
    void init(int n_) { n = n_; bit.assign(n + 2, 0); }
    void add(int i, long long v) { for (; i <= n; i += i & -i) bit[i] += v; }
    long long sum(int i) const { long long r = 0; for (; i > 0; i -= i & -i) r += bit[i]; return r; }
    void range_add(int l, int r, long long v) {
        if (l > r) return;
        add(l, v);
        add(r + 1, -v);
    }
    long long point(int i) const { return sum(i); }
};

struct TrieAC {
    vector<int> head;              // trie adjacency
    vector<int> to, nxt;
    vector<unsigned char> ch;

    vector<int> link;              // failure link

    TrieAC() { newNode(); }

    int newNode() {
        head.push_back(-1);
        link.push_back(0);
        return (int)head.size() - 1;
    }

    int findChild(int v, int c) const {
        for (int e = head[v]; e != -1; e = nxt[e]) {
            if ((int)ch[e] == c) return to[e];
        }
        return -1;
    }

    int addChild(int v, int c) {
        int u = newNode();
        to.push_back(u);
        nxt.push_back(head[v]);
        ch.push_back((unsigned char)c);
        head[v] = (int)to.size() - 1;
        return u;
    }

    int insertWord(const string &s) {
        int v = 0;
        for (char cc : s) {
            int c = cc - 'a';
            int u = findChild(v, c);
            if (u == -1) u = addChild(v, c);
            v = u;
        }
        return v;
    }

    int step(int &state, int c) const {
        while (true) {
            int u = findChild(state, c);
            if (u != -1) { state = u; return state; }
            if (state == 0) return 0;
            state = link[state];
        }
    }

    void buildFailure() {
        queue<int> q;
        for (int e = head[0]; e != -1; e = nxt[e]) {
            int u = to[e];
            link[u] = 0;
            q.push(u);
        }

        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int u = to[e];
                int c = (int)ch[e];

                int f = link[v];
                while (f != 0 && findChild(f, c) == -1) f = link[f];
                int go = findChild(f, c);
                if (go == -1) go = 0;
                link[u] = go;

                q.push(u);
            }
        }
    }
};

struct Query {
    int l, r, id;
    string d;
};

int main() {
    FastInput in;

    int n;
    if (!in.readInt(n)) return 0;

    TrieAC ac;
    vector<int> terminal(n);

    string tmp;
    for (int i = 0; i < n; i++) {
        in.readString(tmp);
        terminal[i] = ac.insertWord(tmp);
    }

    vector<int> health(n);
    for (int i = 0; i < n; i++) in.readInt(health[i]);

    ac.buildFailure();

    int nodes = (int)ac.head.size();

    // Build failure tree as adjacency arrays (memory light)
    vector<int> headF(nodes, -1);
    vector<int> toF(nodes - 1), nxtF(nodes - 1);
    int ec = 0;
    for (int v = 1; v < nodes; v++) {
        int p = ac.link[v];
        toF[ec] = v;
        nxtF[ec] = headF[p];
        headF[p] = ec;
        ec++;
    }

    // Euler tour iterative
    vector<int> tin(nodes, 0), tout(nodes, 0), it(nodes, -1);
    int timer = 0;

    vector<int> st;
    st.reserve(nodes);
    st.push_back(0);
    it[0] = headF[0];

    while (!st.empty()) {
        int v = st.back();
        if (tin[v] == 0) tin[v] = ++timer;

        int &e = it[v];
        if (e != -1) {
            int u = toF[e];
            e = nxtF[e];
            st.push_back(u);
            it[u] = headF[u];
        } else {
            tout[v] = timer;
            st.pop_back();
        }
    }

    int s;
    in.readInt(s);
    vector<Query> queries(s);
    for (int i = 0; i < s; i++) {
        int l, r;
        string d;
        in.readInt(l);
        in.readInt(r);
        in.readString(d);
        queries[i] = {l, r, i, std::move(d)};
    }

    vector<long long> FR(s, 0), FL(s, 0);

    auto evalDNA = [&](const string &d, const BIT &bit) -> long long {
        long long total = 0;
        int state = 0;
        for (char cc : d) {
            int c = cc - 'a';
            ac.step(state, c);
            total += bit.point(tin[state]);
        }
        return total;
    };

    auto computeF = [&](bool useR, vector<long long> &out) {
        vector<int> ord;
        ord.reserve(s);
        for (int i = 0; i < s; i++) {
            int k = useR ? queries[i].r : (queries[i].l - 1);
            if (k >= 0) ord.push_back(i);
            else out[queries[i].id] = 0;
        }

        sort(ord.begin(), ord.end(), [&](int i, int j) {
            int ki = useR ? queries[i].r : (queries[i].l - 1);
            int kj = useR ? queries[j].r : (queries[j].l - 1);
            return ki < kj;
        });

        BIT bit(timer + 2);
        int cur = 0;

        for (int qi : ord) {
            int k = useR ? queries[qi].r : (queries[qi].l - 1);
            if (k >= n) k = n - 1;

            while (cur <= k) {
                int v = terminal[cur];
                bit.range_add(tin[v], tout[v], (long long)health[cur]);
                cur++;
            }

            out[queries[qi].id] = evalDNA(queries[qi].d, bit);
        }
    };

    computeF(true, FR);
    computeF(false, FL);

    long long mn = LLONG_MAX, mx = LLONG_MIN;
    for (int i = 0; i < s; i++) {
        long long val = FR[i] - FL[i];
        mn = min(mn, val);
        mx = max(mx, val);
    }

    printf("%lld %lld\n", mn, mx);
    return 0;
}
