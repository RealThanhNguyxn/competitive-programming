#include <bits/stdc++.h>
using namespace std;

const int N = 300005;

int n, m, q;
vector<pair<int, int>> edgesByWeight[N];

int fa[N], heightRank[N], terminalRep[N];
int mstFa[N];

int rollbackTop;
int *changedPtr[N * 3];
int oldValue[N * 3];

long long ans;

int findRollback(int x) {
    return fa[x] == x ? x : findRollback(fa[x]);
}

int findMst(int x) {
    return mstFa[x] == x ? x : mstFa[x] = findMst(mstFa[x]);
}

inline void saveChange(int &x) {
    changedPtr[++rollbackTop] = &x;
    oldValue[rollbackTop] = x;
}

inline void rollbackOne() {
    *changedPtr[rollbackTop] = oldValue[rollbackTop];
    --rollbackTop;
}

inline void mergeOriginal(int x, int y, int cost) {
    int rx = findRollback(x);
    int ry = findRollback(y);

    if (rx == ry) return;

    int px = terminalRep[rx];
    int py = terminalRep[ry];

    if (px != 0 && py != 0) {
        int mx = findMst(px);
        int my = findMst(py);

        if (mx != my) {
            ans += cost;
            mstFa[mx] = my;
        }
    }

    if (heightRank[rx] > heightRank[ry]) {
        swap(rx, ry);
    }

    saveChange(heightRank[ry]);
    heightRank[ry] = max(heightRank[ry], heightRank[rx] + 1);

    saveChange(terminalRep[ry]);
    terminalRep[ry] = max(terminalRep[ry], terminalRep[rx]);

    saveChange(fa[rx]);
    fa[rx] = ry;
}

void divideConquer(int l, int r, int mex) {
    if (l == r) return;

    int checkpoint = rollbackTop;
    int mid = (l + r) >> 1;

    for (int w = r; w >= mid + 1; --w) {
        for (auto [u, v] : edgesByWeight[w]) {
            mergeOriginal(u, v, mex);
        }
    }

    divideConquer(l, mid, mex);

    while (rollbackTop > checkpoint) {
        rollbackOne();
    }

    for (int w = l; w <= mid; ++w) {
        if (!edgesByWeight[w].empty() && mex == w) {
            ++mex;
        }

        for (auto [u, v] : edgesByWeight[w]) {
            mergeOriginal(u, v, mex);
        }
    }

    divideConquer(mid + 1, r, mex);

    while (rollbackTop > checkpoint) {
        rollbackOne();
    }
}

void solve() {
    cin >> n >> m >> q;

    for (int i = 0; i <= m; ++i) {
        edgesByWeight[i].clear();
    }

    for (int i = 1; i <= m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edgesByWeight[w].push_back({u, v});
    }

    vector<int> colors(q);
    for (int i = 0; i < q; ++i) {
        cin >> colors[i];
    }

    sort(colors.begin(), colors.end());
    colors.erase(unique(colors.begin(), colors.end()), colors.end());

    int k = (int)colors.size();

    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
        heightRank[i] = 1;
        terminalRep[i] = 0;
    }

    for (int i = 0; i < k; ++i) {
        terminalRep[colors[i]] = i + 1;
    }

    for (int i = 1; i <= k; ++i) {
        mstFa[i] = i;
    }

    rollbackTop = 0;
    ans = 0;

    divideConquer(0, m, 0);

    for (int i = 1; i <= k; ++i) {
        if (findMst(i) != findMst(1)) {
            cout << -1 << '\n';
            return;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        solve();
    }

    return 0;
}