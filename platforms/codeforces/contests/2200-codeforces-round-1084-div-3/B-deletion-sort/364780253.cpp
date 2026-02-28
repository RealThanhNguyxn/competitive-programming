#include <bits/stdc++.h>
using namespace std;

static bool is_non_decreasing(const vector<int>& a, int mask) {
    int last = -1;
    bool first = true;
    for (int i = 0; i < (int)a.size(); i++) {
        if (mask & (1 << i)) {
            if (first) {
                last = a[i];
                first = false;
            } else {
                if (a[i] < last) return false;
                last = a[i];
            }
        }
    }
    return true; // empty/1-element also non-decreasing
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        int full = (1 << n) - 1;
        vector<char> vis(1 << n, 0);
        queue<int> q;
        vis[full] = 1;
        q.push(full);

        int ans = n; // worst case: can't delete anything

        while (!q.empty()) {
            int mask = q.front();
            q.pop();

            if (is_non_decreasing(a, mask)) {
                ans = min(ans, __builtin_popcount((unsigned)mask));
                continue; // game ends here, cannot delete further
            }

            for (int i = 0; i < n; i++) if (mask & (1 << i)) {
                int nxt = mask ^ (1 << i);
                if (!vis[nxt]) {
                    vis[nxt] = 1;
                    q.push(nxt);
                }
            }
        }

        cout << ans << '\n';
    }
    return 0;
}