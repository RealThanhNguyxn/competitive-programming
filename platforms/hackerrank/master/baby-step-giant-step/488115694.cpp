#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int64 solveQuery(int64 a, int64 b, int64 d) {
    if (d == 0) return 0;
    if (d == a || d == b) return 1;
    // Two b-steps reach any distance in [0, 2b]; k b-steps (k >= 2) reach [0, kb].
    if (d < b) return 2;
    return (d + b - 1) / b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    if (!(cin >> q)) return 0;
    while (q--) {
        int64 a, b, d;
        cin >> a >> b >> d;
        cout << solveQuery(a, b, d) << "\n";
    }
    return 0;
}
