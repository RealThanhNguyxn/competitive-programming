#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

// For each point, sum of |a_i - a_j| over all j, via sorting + prefix sums.
vector<int64> absSums(const vector<int64>& a) {
    int n = (int)a.size();
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int i, int j) { return a[i] < a[j]; });
    vector<int64> pref(n + 1, 0);
    for (int i = 0; i < n; i++) pref[i + 1] = pref[i] + a[idx[i]];
    vector<int64> res(n);
    for (int i = 0; i < n; i++) {
        int64 v = a[idx[i]];
        int64 left = v * i - pref[i];
        int64 right = (pref[n] - pref[i + 1]) - v * (n - i - 1);
        res[idx[i]] = left + right;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int64> u(n), v(n);
    for (int i = 0; i < n; i++) {
        int64 x, y;
        cin >> x >> y;
        u[i] = x + y;
        v[i] = x - y;
    }
    // Chebyshev distance = (|du| + |dv|) / 2.
    vector<int64> su = absSums(u);
    vector<int64> sv = absSums(v);
    int64 best = LLONG_MAX;
    for (int i = 0; i < n; i++) best = min(best, (su[i] + sv[i]) / 2);
    cout << best << "\n";
    return 0;
}
