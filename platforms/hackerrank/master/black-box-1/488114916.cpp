#include <bits/stdc++.h>
using namespace std;

vector<int> solve(vector<int> a) {
    int m = (int)a.size();
    vector<int> ans(m, 0);
    if (m == 0) return ans;

    // Segment tree over time: value v active on [add, del) goes to O(log m) nodes.
    vector<vector<int>> seg(4 * m);
    auto addInterval = [&](auto&& self, int node, int l, int r, int ql, int qr, int v) -> void {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            seg[node].push_back(v);
            return;
        }
        int mid = (l + r) / 2;
        self(self, node * 2, l, mid, ql, qr, v);
        self(self, node * 2 + 1, mid + 1, r, ql, qr, v);
    };

    unordered_map<int, int> addTime;
    addTime.reserve(m * 2);
    for (int t = 0; t < m; t++) {
        int x = a[t];
        if (x > 0) {
            addTime[x] = t;
        } else {
            int v = -x;
            auto it = addTime.find(v);
            int from = it->second;
            addTime.erase(it);
            if (from <= t - 1) addInterval(addInterval, 1, 0, m - 1, from, t - 1, v);
        }
    }
    for (auto& kv : addTime) {
        addInterval(addInterval, 1, 0, m - 1, kv.second, m - 1, kv.first);
    }

    int basis[31] = {0};
    vector<int> changes;
    changes.reserve(64);

    auto basisInsert = [&](int x) {
        for (int b = 30; b >= 0; b--) {
            if (!((x >> b) & 1)) continue;
            if (!basis[b]) {
                basis[b] = x;
                changes.push_back(b);
                return;
            }
            x ^= basis[b];
        }
    };

    auto maxXor = [&]() {
        int res = 0;
        for (int b = 30; b >= 0; b--) {
            if (basis[b] && (res ^ basis[b]) > res) res ^= basis[b];
        }
        return res;
    };

    function<void(int, int, int)> dfs = [&](int node, int l, int r) {
        int snapshot = (int)changes.size();
        for (int v : seg[node]) basisInsert(v);
        if (l == r) {
            ans[l] = maxXor();
        } else {
            int mid = (l + r) / 2;
            dfs(node * 2, l, mid);
            dfs(node * 2 + 1, mid + 1, r);
        }
        while ((int)changes.size() > snapshot) {
            basis[changes.back()] = 0;
            changes.pop_back();
        }
    };
    dfs(1, 0, m - 1);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<int> res = solve(a);
    for (int x : res) cout << x << "\n";
    return 0;
}
