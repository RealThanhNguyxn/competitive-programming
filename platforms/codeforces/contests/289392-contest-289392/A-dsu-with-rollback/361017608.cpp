#include <bits/stdc++.h>
using namespace std;

struct DSURollback {
    int n;
    vector<int> parent, sz;
    int comps;

    struct Change {
        int a;       // new parent root
        int b;       // attached root
        int szb;     // size of b before attach
        bool merged; // whether it was a real merge
    };

    vector<Change> st;      // history stack
    vector<int> checkpoints; // stack sizes at persist

    DSURollback(int n) : n(n), parent(n + 1), sz(n + 1, 1), comps(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) x = parent[x];
        return x;
    }

    int unite(int u, int v) {
        int ru = find(u), rv = find(v);
        if (ru == rv) {
            st.push_back({-1, -1, 0, false}); // dummy
            return comps;
        }
        if (sz[ru] < sz[rv]) swap(ru, rv); // ru is bigger

        // attach rv to ru
        st.push_back({ru, rv, sz[rv], true});
        parent[rv] = ru;
        sz[ru] += sz[rv];
        comps--;
        return comps;
    }

    void persist() {
        checkpoints.push_back((int)st.size());
    }

    int rollback() {
        int target = checkpoints.back();
        checkpoints.pop_back();

        while ((int)st.size() > target) {
            auto ch = st.back();
            st.pop_back();
            if (!ch.merged) continue;

            // undo merge: b was attached to a
            int a = ch.a, b = ch.b;
            parent[b] = b;
            sz[a] -= ch.szb;
            comps++;
        }
        return comps;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    DSURollback dsu(n);

    for (int i = 0; i < m; i++) {
        string op;
        cin >> op;
        if (op == "union") {
            int u, v;
            cin >> u >> v;
            cout << dsu.unite(u, v) << "\n";
        } else if (op == "persist") {
            dsu.persist();
        } else if (op == "rollback") {
            cout << dsu.rollback() << "\n";
        }
    }
    return 0;
}
