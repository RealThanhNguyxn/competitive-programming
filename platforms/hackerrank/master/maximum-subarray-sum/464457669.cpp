#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

static inline int64 add_mod(int64 a, int64 b, int64 m) {
    __int128 x = (__int128)a + (__int128)b;
    x %= m;
    return (int64)x;
}

int64 maximumSum(const vector<int64>& a, int64 m) {
    set<int64> seen;
    int64 pref = 0;
    int64 ans = 0;

    for (int64 x : a) {
        x %= m;
        pref = add_mod(pref, x, m);

        // Case 1: subarray starts at index 0
        ans = max(ans, pref);

        // Case 2: use a previous prefix > pref
        auto it = seen.upper_bound(pref);
        if (it != seen.end()) {
            int64 cand = (pref - *it + m) % m;
            ans = max(ans, cand);
        }

        seen.insert(pref);

        // Best possible value
        if (ans == m - 1) break;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    while (q--) {
        int n;
        int64 m;
        cin >> n >> m;

        vector<int64> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        cout << maximumSum(a, m) << '\n';
    }
    return 0;
}
