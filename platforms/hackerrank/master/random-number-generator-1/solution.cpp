#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using ld = long double;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    vector<int> queries(T);
    int maxN = 0;
    for (int i = 0; i < T; i++) {
        cin >> queries[i];
        maxN = max(maxN, queries[i]);
    }
    vector<ld> H(maxN + 1, 0.0L);
    ld sum = 0.0L, comp = 0.0L;
    for (int i = 1; i <= maxN; i++) {
        ld y = 1.0L / (ld)i - comp;
        ld t = sum + y;
        comp = (t - sum) - y;
        sum = t;
        H[i] = sum;
    }
    cout << fixed << setprecision(15);
    for (int N : queries) {
        if (N == 1) {
            cout << "0.000000000000000\n";
            continue;
        }
        auto Hk = [&](int k) -> ld { return H[N] - H[N - k]; };
        auto phi = [&](int k) -> ld { return (ld)(N - k) * Hk(k) - (ld)(k - 2); };
        int lo = 2, hi = N, k0 = N;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (phi(mid) <= 0.0L) {
                k0 = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        int k = k0;
        int m = N - k + 1;
        ld hk = Hk(k);
        int64 S1 = (int64)N * (N + 1) / 2 - (int64)m * (m - 1) / 2;
        ld f = (ld)S1 / 4.0L - (ld)(k - 2) * (k - 2) / (4.0L * hk);
        ld ratio = 2.0L * f / (ld)(2 * N - 1);
        cout << (double)ratio << "\n";
    }
    return 0;
}
