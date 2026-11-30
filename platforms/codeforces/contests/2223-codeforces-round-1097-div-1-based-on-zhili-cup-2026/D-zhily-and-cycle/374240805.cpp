#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;

    DSU() {}
    DSU(int n) {
        p.resize(n);
        iota(p.begin(), p.end(), 0);
    }

    int find(int x) {
        if (p[x] == x) return x;
        return p[x] = find(p[x]);
    }

    bool unite_to(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        p[y] = x;
        return true;
    }
};

void solve() {
    int n;
    cin >> n;

    vector<int> a(n + 1);
    vector<vector<int>> bucket(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        bucket[a[i]].push_back(i);
    }

    vector<int> nxt(n + 1, 0);

    priority_queue<pair<int, int>> pq;

    for (int j = 1; j <= n; j++) {
        for (int v : bucket[j]) {
            pq.push({a[v], v});
        }

        if (pq.empty()) {
            cout << "No\n";
            return;
        }

        int v = pq.top().second;
        pq.pop();

        nxt[v] = j;
    }

    vector<int> cid(n + 1, -1);
    int cycles = 0;

    for (int i = 1; i <= n; i++) {
        if (cid[i] != -1) continue;

        int x = i;
        while (cid[x] == -1) {
            cid[x] = cycles;
            x = nxt[x];
        }

        cycles++;
    }

    DSU dsu(cycles);
    int cnt = cycles;

    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);

    sort(ord.begin(), ord.end(), [&](int x, int y) {
        if (a[x] != a[y]) return a[x] < a[y];
        return nxt[x] > nxt[y];
    });

    int mx = ord[0];

    for (int id = 1; id < n; id++) {
        int v = ord[id];

        if (a[v] > nxt[mx]) {
            mx = v;
            continue;
        }

        int cmx = dsu.find(cid[mx]);
        int cv = dsu.find(cid[v]);

        if (cmx != cv) {
            swap(nxt[mx], nxt[v]);
            dsu.unite_to(cmx, cv);
            cnt--;
            mx = v;
        } else {
            if (nxt[v] > nxt[mx]) {
                mx = v;
            }
        }
    }

    if (cnt != 1) {
        cout << "No\n";
        return;
    }

    cout << "Yes\n";

    vector<int> ans;
    int x = 1;

    do {
        ans.push_back(x);
        x = nxt[x];
    } while (x != 1);

    for (int v : ans) {
        cout << v << ' ';
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}