#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev, cap;
};

void addEdge(vector<vector<Edge>>& g, int u, int v) {
    Edge a{v, (int)g[v].size(), 1};
    Edge b{u, (int)g[u].size(), 0};

    g[u].push_back(a);
    g[v].push_back(b);
}

int maxFlow2(vector<vector<Edge>>& g, int s, int t) {
    int n = (int)g.size();
    int flow = 0;

    while (flow < 2) {
        vector<int> pv(n, -1), pe(n, -1);
        queue<int> q;

        q.push(s);
        pv[s] = s;

        while (!q.empty() && pv[t] == -1) {
            int u = q.front();
            q.pop();

            for (int i = 0; i < (int)g[u].size(); ++i) {
                Edge& e = g[u][i];

                if (e.cap == 0 || pv[e.to] != -1)
                    continue;

                pv[e.to] = u;
                pe[e.to] = i;
                q.push(e.to);

                if (e.to == t)
                    break;
            }
        }

        if (pv[t] == -1)
            break;

        for (int v = t; v != s; v = pv[v]) {
            Edge& e = g[pv[v]][pe[v]];
            --e.cap;
            ++g[v][e.rev].cap;
        }

        ++flow;
    }

    return flow;
}

void solve() {
    int N, M;
    cin >> N >> M;

    vector<pair<int, int>> a(M);
    for (auto& [l, r] : a)
        cin >> l >> r;

    // Sort L increasing, R decreasing.
    sort(a.begin(), a.end(), [](const auto& x, const auto& y) {
        if (x.first != y.first)
            return x.first < y.first;
        return x.second > y.second;
    });

    // Remove duplicate intervals.
    a.erase(unique(a.begin(), a.end()), a.end());

    int m = (int)a.size();

    // suffixMin[i] = index with minimum R in [i, m-1].
    vector<int> suffixMin(m);
    suffixMin[m - 1] = m - 1;

    for (int i = m - 2; i >= 0; --i) {
        int j = suffixMin[i + 1];

        suffixMin[i] =
            (a[i].second <= a[j].second ? i : j);
    }

    vector<bool> removed(m, false);
    vector<int> diff(N + 2, 0);

    auto markZero = [&](int l, int r) {
        if (l > r)
            return;

        ++diff[l];
        --diff[r + 1];
    };

    // Remove intervals containing another interval.
    for (int i = 0; i + 1 < m; ++i) {
        int j = suffixMin[i + 1];

        if (a[j].second <= a[i].second) {
            removed[i] = true;

            markZero(a[i].first, a[j].first - 1);
            markZero(a[j].second + 1, a[i].second);
        }
    }

    // Determine positions forced to zero.
    vector<bool> zero(N + 1, false);
    int cur = 0;

    for (int p = 1; p <= N; ++p) {
        cur += diff[p];
        zero[p] = (cur > 0);
    }

    // Keep only intervals that contain no other interval.
    vector<pair<int, int>> kept;

    for (int i = 0; i < m; ++i) {
        if (!removed[i])
            kept.push_back(a[i]);
    }

    int K = (int)kept.size();

    // Nodes are 1, 2, ..., K+1.
    vector<vector<Edge>> g(K + 2);

    // Two pointers:
    // u = first interval with R >= p
    // v = last interval with L <= p
    int u = 0, v = -1;

    for (int p = 1; p <= N; ++p) {
        while (u < K && kept[u].second < p)
            ++u;

        while (v + 1 < K && kept[v + 1].first <= p)
            ++v;

        if (zero[p] || u >= K || u > v)
            continue;

        // Position p belongs to intervals [u, v].
        addEdge(g, u + 1, v + 2);
    }

    cout << (maxFlow2(g, 1, K + 1) == 2
                 ? "Yes\n"
                 : "No\n");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
        solve();

    return 0;
}
