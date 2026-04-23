#include <bits/stdc++.h>
using namespace std;

static pair<vector<int>, vector<int>> get_chain(
    int start,
    int rank,
    const vector<int>& k,
    const vector<int>& g
) {
    if (rank == 0) {
        return {{start}, {}};
    }

    auto cur = get_chain(start, rank - 1, k, g);
    int cnt = g[rank - 1] / g[rank];

    for (int rep = 1; rep < cnt; ++rep) {
        cur.second.push_back(k[rank]);
        int next_start = (cur.first.back() + k[rank]) % k[0];
        auto nxt = get_chain(next_start, rank - 1, k, g);

        cur.first.insert(cur.first.end(), nxt.first.begin(), nxt.first.end());
        cur.second.insert(cur.second.end(), nxt.second.begin(), nxt.second.end());
    }
    return cur;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> k(m);
        for (int i = 0; i < m; ++i) cin >> k[i];

        vector<int> g = k;
        for (int i = 1; i < m; ++i) {
            g[i] = gcd(g[i - 1], k[i]);
        }

        if (g.back() != 1) {
            cout << -1 << '\n';
            continue;
        }

        if (k[0] == 1) {
            for (int i = 0; i < n; ++i) {
                if (i) cout << ' ';
                cout << i;
            }
            cout << '\n';
            continue;
        }

        auto chain = get_chain(0, m - 1, k, g);
        const vector<int>& classes = chain.first;
        const vector<int>& add = chain.second;

        vector<int> ans;
        ans.reserve(n);

        int new_begin = 0;

        for (int i = 0; i < (int)classes.size(); ++i) {
            int r = classes[i];

            int new_end = -1;
            for (int x = r; x < n; x += k[0]) {
                if (x != new_begin) {
                    new_end = x;
                    break;
                }
            }

            ans.push_back(new_begin);
            for (int x = r; x < n; x += k[0]) {
                if (x != new_begin && x != new_end) {
                    ans.push_back(x);
                }
            }
            ans.push_back(new_end);

            if (i + 1 < (int)classes.size()) {
                new_begin = new_end + add[i];
            }
        }

        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }

    return 0;
}