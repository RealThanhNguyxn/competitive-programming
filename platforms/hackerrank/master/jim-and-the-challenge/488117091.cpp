#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, d;
    if (!(cin >> n >> d)) return 0;
    vector<int64> H(n);
    vector<vector<int64>> X(n, vector<int64>(d));
    for (int i = 0; i < n; i++) {
        cin >> H[i];
        for (int k = 0; k < d; k++) cin >> X[i][k];
    }
    const int64 MOD = 1000000009LL;
    i128 ans = 0;
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    // Manhattan distance separates per dimension.
    for (int k = 0; k < d; k++) {
        sort(idx.begin(), idx.end(), [&](int i, int j) { return X[i][k] < X[j][k]; });
        i128 prefH = 0;
        i128 prefHX = 0;
        for (int id : idx) {
            i128 term = (i128)H[id] * ((i128)X[id][k] * prefH - prefHX);
            ans += term;
            prefH += H[id];
            prefHX += (i128)H[id] * X[id][k];
        }
    }
    int64 out = (int64)(ans % MOD);
    cout << out << "\n";
    return 0;
}
