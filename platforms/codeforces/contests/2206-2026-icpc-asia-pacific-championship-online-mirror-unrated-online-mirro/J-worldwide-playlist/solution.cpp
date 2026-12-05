#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, d;
    cin >> n >> d;

    vector<int> a(n + 1), b(n + 1), posA(n + 1), posB(n + 1), v(n + 1);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        posA[a[i]] = i;
    }
    for (int i = 1; i <= n; ++i) {
        cin >> b[i];
        posB[b[i]] = i;
    }

    for (int i = 1; i <= n; ++i) v[i] = posA[b[i]];

    long long cnt = 0;
    auto bad = [&](int i) -> int {
        if (i < 1 || i >= n) return 0;
        return v[i] > v[i + 1];
    };

    for (int i = 1; i < n; ++i) cnt += bad(i);

    auto answer = [&]() -> long long {
        return 1LL * v[n] - n + 1LL * n * cnt;
    };

    auto collect_edges = [&](int x, int y) {
        vector<int> edges;
        for (int p : {x, y}) {
            if (p - 1 >= 1) edges.push_back(p - 1);
            if (p <= n - 1) edges.push_back(p);
        }
        sort(edges.begin(), edges.end());
        edges.erase(unique(edges.begin(), edges.end()), edges.end());
        return edges;
    };

    cout << answer() << '\n';

    for (int day = 2; day <= d; ++day) {
        int c, x, y;
        cin >> c >> x >> y;

        if (c == 1) {
            // swap a[x], a[y]
            int song1 = a[x];
            int song2 = a[y];

            int p1 = posB[song1];
            int p2 = posB[song2];

            auto edges = collect_edges(p1, p2);
            for (int e : edges) cnt -= bad(e);

            swap(a[x], a[y]);
            posA[song1] = y;
            posA[song2] = x;

            v[p1] = posA[song1];
            v[p2] = posA[song2];

            for (int e : edges) cnt += bad(e);
        } else {
            // swap b[x], b[y]
            auto edges = collect_edges(x, y);
            for (int e : edges) cnt -= bad(e);

            int song1 = b[x];
            int song2 = b[y];

            swap(b[x], b[y]);
            posB[song1] = y;
            posB[song2] = x;

            swap(v[x], v[y]);

            for (int e : edges) cnt += bad(e);
        }

        cout << answer() << '\n';
    }

    return 0;
}