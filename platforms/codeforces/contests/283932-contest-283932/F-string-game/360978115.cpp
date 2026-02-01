#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t, p;
    cin >> t >> p;
    int n = (int)t.size(), m = (int)p.size();

    vector<int> delTime(n + 1); // 1-indexed positions in t
    for (int step = 1; step <= n; ++step) {
        int idx;
        cin >> idx;
        delTime[idx] = step;
    }

    auto can = [&](int k) -> bool {
        int j = 0;
        for (int i = 1; i <= n && j < m; ++i) {
            if (delTime[i] <= k) continue;          // deleted
            if (t[i - 1] == p[j]) ++j;              // match subsequence
        }
        return j == m;
    };

    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2; // upper mid
        if (can(mid)) lo = mid;
        else hi = mid - 1;
    }

    cout << lo << "\n";
    return 0;
}
