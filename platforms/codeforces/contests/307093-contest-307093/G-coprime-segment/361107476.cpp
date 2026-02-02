#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    const int INF = 1e9;
    int ans = INF;

    vector<pair<long long,int>> prev, cur;
    prev.reserve(100);
    cur.reserve(100);

    for (int i = 0; i < n; i++) {
        cur.clear();

        // start new subarray at i
        cur.push_back({a[i], 1});

        // extend previous subarrays
        for (auto [g, len] : prev) {
            long long ng = std::gcd(g, a[i]);
            int nlen = len + 1;

            if (cur.back().first == ng) {
                cur.back().second = min(cur.back().second, nlen);
            } else {
                cur.push_back({ng, nlen});
            }
        }

        // check gcd == 1
        for (auto [g, len] : cur) {
            if (g == 1) ans = min(ans, len);
        }

        prev.swap(cur);
    }

    cout << (ans == INF ? -1 : ans) << "\n";
    return 0;
}
