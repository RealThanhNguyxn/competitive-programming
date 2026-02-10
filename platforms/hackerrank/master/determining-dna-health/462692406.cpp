#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;
    Fenwick(int n = 0) : n(n), bit(n + 2, 0) {}
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) bit[i] += v;
    }
    long long sumPrefix(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    // range add [l..r] by using difference BIT, point query via prefix sum
    void rangeAdd(int l, int r, long long v) {
        if (l > r) return;
        add(l, v);
        add(r + 1, -v);
    }
    long long pointQuery(int i) const {
        return sumPrefix(i);
    }
};

struct Node {
    array<int, 26> next;
    int link;
    Node() : link(0) { next.fill(-1); }
};

struct Event {
    int x;          // prefix endpoint
    int qid;        // query id
    int sign;       // +1 or -1
    const string* dna;
    bool operator<(const Event& other) const { return x < other.x; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> genes(n);
    for (int i = 0; i < n; i++) cin >> genes[i];
    vector<long long> health(n);
    for (int i = 0; i < n; i++) cin >> health[i];

    // Build Aho-Corasick trie
    vector<Node> st;
    st.reserve(1);
    st.push_back(Node()); // root = 0

    vector<int> endNode(n);

    for (int i = 0; i < n; i++) {
        int v = 0;
        for (char ch : genes[i]) {
            int c = ch - 'a';
            if (st[v].next[c] == -1) {
                st[v].next[c] = (int)st.size();
                st.push_back(Node());
            }
            v = st[v].next[c];
        }
        endNode[i] = v;
    }

    // Build failure links and complete transitions
    queue<int> q;
    for (int c = 0; c < 26; c++) {
        int v = st[0].next[c];
        if (v != -1) {
            st[v].link = 0;
            q.push(v);
        } else {
            st[0].next[c] = 0; // missing goto from root goes to root
        }
    }

    while (!q.empty()) {
        int v = q.front(); q.pop();
        int linkv = st[v].link;
        for (int c = 0; c < 26; c++) {
            int u = st[v].next[c];
            if (u != -1) {
                st[u].link = st[linkv].next[c];
                q.push(u);
            } else {
                st[v].next[c] = st[linkv].next[c];
            }
        }
    }

    int S = (int)st.size();

    // Build failure tree adjacency using forward-star to save memory
    vector<int> head(S, -1);
    vector<int> to(S - 1), nxt(S - 1);
    int ec = 0;
    for (int v = 1; v < S; v++) {
        int p = st[v].link;
        to[ec] = v;
        nxt[ec] = head[p];
        head[p] = ec;
        ec++;
    }

    // Euler tour (iterative) to get tin/tout for subtree ranges
    vector<int> tin(S), tout(S);
    int timer = 0;
    struct Frame { int v; int e; };
    vector<Frame> stack;
    stack.reserve(S);

    tin[0] = ++timer;
    stack.push_back({0, head[0]});

    while (!stack.empty()) {
        int v = stack.back().v;
        int &e = stack.back().e;

        if (e == -1) {
            tout[v] = timer;
            stack.pop_back();
            continue;
        }
        int id = e;
        e = nxt[e];
        int u = to[id];
        tin[u] = ++timer;
        stack.push_back({u, head[u]});
    }

    Fenwick bit(timer + 2);

    int sCount;
    cin >> sCount;

    vector<string> dnas(sCount);
    vector<int> L(sCount), R(sCount);

    for (int i = 0; i < sCount; i++) {
        cin >> L[i] >> R[i] >> dnas[i];
    }

    // Build events: ans[i] = F(R[i]) - F(L[i]-1)
    vector<Event> events;
    events.reserve(2 * sCount);
    for (int i = 0; i < sCount; i++) {
        events.push_back({R[i], i, +1, &dnas[i]});
        events.push_back({L[i] - 1, i, -1, &dnas[i]});
    }
    sort(events.begin(), events.end());

    auto evalDNA = [&](const string& dna) -> long long {
        long long total = 0;
        int v = 0;
        for (char ch : dna) {
            int c = ch - 'a';
            v = st[v].next[c];
            total += bit.pointQuery(tin[v]);
        }
        return total;
    };

    // Process events in increasing x, activating genes 0..x
    vector<long long> ans(sCount, 0);
    int ptr = -1; // last activated gene index
    for (const auto& ev : events) {
        while (ptr < ev.x) {
            ptr++;
            if (ptr >= n) break;
            int node = endNode[ptr];
            bit.rangeAdd(tin[node], tout[node], health[ptr]);
        }
        long long val = 0;
        if (ev.x >= 0) { // normal
            val = evalDNA(*ev.dna);
        } else {
            // no active genes
            val = 0;
        }
        ans[ev.qid] += (long long)ev.sign * val;
    }

    long long mn = LLONG_MAX, mx = LLONG_MIN;
    for (int i = 0; i < sCount; i++) {
        mn = min(mn, ans[i]);
        mx = max(mx, ans[i]);
    }
    cout << mn << " " << mx << "\n";
    return 0;
}
