#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int64 r1, r2;
        cin >> r1 >> r2;
        int64 p1[3], a1[3], p2[3], a2[3];
        for (int i = 0; i < 3; i++) cin >> p1[i];
        for (int i = 0; i < 3; i++) cin >> a1[i];
        for (int i = 0; i < 3; i++) cin >> p2[i];
        for (int i = 0; i < 3; i++) cin >> a2[i];

        // Relative position: p(u) = p0 + a * u with u = t^2 / 2 >= 0.
        int64 p0[3], a[3];
        for (int i = 0; i < 3; i++) {
            p0[i] = p1[i] - p2[i];
            a[i] = a1[i] - a2[i];
        }
        int64 p0sq = 0, asq = 0, dot = 0;
        for (int i = 0; i < 3; i++) {
            p0sq += p0[i] * p0[i];
            asq += a[i] * a[i];
            dot += p0[i] * a[i];
        }
        int64 reach = (r1 + r2) * (r1 + r2);
        bool contact = false;
        if (asq == 0 || dot >= 0) {
            contact = p0sq <= reach;
        } else {
            // min |p|^2 = p0sq - dot^2 / asq <= reach
            contact = p0sq * asq - dot * dot <= reach * asq;
        }
        cout << (contact ? "YES" : "NO") << "\n";
    }
    return 0;
}
