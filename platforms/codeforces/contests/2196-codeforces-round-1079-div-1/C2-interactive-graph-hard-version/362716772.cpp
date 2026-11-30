#include <bits/stdc++.h>
using namespace std;

static vector<int> ask(long long k) {
    cout << "? " << k << '\n' << flush;
    int q;
    if (!(cin >> q)) exit(0);
    if (q == -1) exit(0);
    vector<int> res(q);
    for (int i = 0; i < q; i++) {
        cin >> res[i];
        res[i]--;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<vector<int>> g(n);
        vector<vector<char>> has(n, vector<char>(n, 0));
        vector<int> cnt(n, -1);

        function<void(int)> calc = [&](int v) {
            if (cnt[v] != -1) return;
            cnt[v] = 1;
            for (int to : g[v]) {
                calc(to);
                cnt[v] += cnt[to];
            }
        };

        vector<int> prev = {0};     // path #1 is always [1]
        long long k = 2;
        int m = 0;

        while (true) {
            vector<int> cur = ask(k);
            if (cur.empty()) break;

            int p = 0;
            int mn = (int)min(prev.size(), cur.size());
            while (p < mn && prev[p] == cur[p]) p++;

            if ((int)prev.size() > p) {
                calc(prev[p]);
            }

            if (p > 0) {
                int u = cur[p - 1], v = cur[p];
                if (!has[u][v]) {
                    has[u][v] = 1;
                    g[u].push_back(v);
                    m++;
                }
            }

            int v = cur[p];
            if (cnt[v] == -1) k++;
            else k += cnt[v];

            prev = std::move(cur);
        }

        cout << "! " << m << '\n';
        for (int i = 0; i < n; i++) {
            for (int to : g[i]) {
                cout << i + 1 << ' ' << to + 1 << '\n';
            }
        }
        cout << flush;
    }
    return 0;
}
