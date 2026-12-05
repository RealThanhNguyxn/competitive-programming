#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent;
    DSU(int n = 0) : parent(n + 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }
    void occupy(int x) {
        parent[x] = find(x + 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> p(n);
    for (int i = 0; i < n; i++) cin >> p[i];

    DSU dsu(n + 1); // we will use indices 1..n+1 (n+1 is sentinel)
    vector<int> ans(n);

    for (int i = 0; i < n; i++) {
        int x = dsu.find(p[i]);
        if (x == n + 1) x = dsu.find(1);  // wrap around
        ans[i] = x;
        dsu.occupy(x);
    }

    for (int i = 0; i < n; i++) {
        cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
