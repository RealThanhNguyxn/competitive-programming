#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using ld = long double;

vector<pair<int64, int64>> makeGroups(int64 sz) {
    vector<pair<int64, int64>> groups;
    if (sz <= 4) {
        for (int64 i = 0; i < sz; i++) groups.push_back({i, 1});
    } else {
        groups.push_back({0, 1});
        groups.push_back({1, 1});
        groups.push_back({2, sz - 4});
        groups.push_back({sz - 2, 1});
        groups.push_back({sz - 1, 1});
    }
    return groups;
}

ld solveQuery(int64 n, int64 m, ld p) {
    ld q = 1.0L - p;
    ld qpow[9];
    qpow[0] = 1.0L;
    for (int i = 1; i < 9; i++) qpow[i] = qpow[i - 1] * q;

    auto degree = [&](int64 r, int64 c) -> int {
        return (r > 0) + (r < n - 1) + (c > 0) + (c < m - 1);
    };

    auto rows = makeGroups(n);
    auto cols = makeGroups(m);
    ld total = 0.0L;

    for (auto [r, rc] : rows) {
        for (auto [c, cc] : cols) {
            ld cnt = (ld)rc * (ld)cc;
            int d = degree(r, c);
            total += cnt * qpow[d];

            if (c < m - 1) {
                int dr = degree(r, c + 1);
                total += cnt * p * qpow[d + dr - 2];
            }
            if (r < n - 1) {
                int dd = degree(r + 1, c);
                total += cnt * p * qpow[d + dd - 2];
            }

            vector<int> nd;
            if (r > 0) nd.push_back(degree(r - 1, c));
            if (r < n - 1) nd.push_back(degree(r + 1, c));
            if (c > 0) nd.push_back(degree(r, c - 1));
            if (c < m - 1) nd.push_back(degree(r, c + 1));
            for (size_t i = 0; i < nd.size(); i++) {
                for (size_t j = i + 1; j < nd.size(); j++) {
                    total += cnt * p * p * qpow[d + nd[i] + nd[j] - 4];
                }
            }
        }
    }
    return total / ((ld)n * (ld)m);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int queries;
    if (!(cin >> queries)) return 0;
    cout << setprecision(15) << fixed;
    while (queries--) {
        int64 n, m;
        ld p;
        cin >> n >> m >> p;
        cout << (double)solveQuery(n, m, p) << "\n";
    }
    return 0;
}
