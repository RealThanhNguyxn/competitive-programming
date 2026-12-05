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

    for (int i = 1; i <= n; ++i) {
        v[i] = posA[b[i]];
    }

    auto bad = [&](int i) -> int {
        if (i < 1 || i >= n) return 0;
        return v[i] > v[i + 1];
    };

    long long cnt = 0;
    for (int i = 1; i < n; ++i) cnt += bad(i);

    auto answer = [&]() -> long long {
        return 1LL * v[n] - n + 1LL * n * cnt;
    };

    auto getEdges = [&](int x, int y) {
        vector<int> e;
        for (int p : {x, y}) {
            if (p - 1 >= 1) e.push_back(p - 1);
            if (p <= n - 1) e.push_back(p);
        }
        sort(e.begin(), e.end());
        e.erase(unique(e.begin(), e.end()), e.end());
        return e;
    };

    cout << answer() << '\n';

    for (int day = 2; day <= d; ++day) {
        int c, x, y;
        cin >> c >> x >> y;

        if (c == 1) {
            // swap a[x], a[y]
            int s1 = a[x], s2 = a[y];
            int p1 = posB[s1], p2 = posB[s2];

            auto edges = getEdges(p1, p2);
            for (int e : edges) cnt -= bad(e);

            swap(a[x], a[y]);
            posA[s1] = y;
            posA[s2] = x;

            v[p1] = posA[s1];
            v[p2] = posA[s2];

            for (int e : edges) cnt += bad(e);
        } else {
            // swap b[x], b[y]
            auto edges = getEdges(x, y);
            for (int e : edges) cnt -= bad(e);

            int s1 = b[x], s2 = b[y];
            swap(b[x], b[y]);
            posB[s1] = y;
            posB[s2] = x;

            swap(v[x], v[y]);

            for (int e : edges) cnt += bad(e);
        }

        cout << answer() << '\n';
    }

    return 0;
}