#include <bits/stdc++.h>
using namespace std;
using ld = long double;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;

    // For s = x + y, sin x + sin y = 2 sin(s/2) cos(d/2) with d = x - y,
    // d == s (mod 2), |d| <= s - 2. Precompute extremal cos(d/2) per parity.
    double maxCos[2] = {-2.0, -2.0}, minCos[2] = {2.0, 2.0};
    int argMax[2] = {0, 0}, argMin[2] = {0, 0};
    vector<double> bestMax(n + 1), bestMin(n + 1);
    vector<int> bestDMax(n + 1), bestDMin(n + 1);
    for (int s = 2; s <= n; s++) {
        int d = s - 2;  // largest |d| newly allowed at this s (parity matches s)
        double c = cos(d / 2.0);
        int par = s & 1;
        if (c > maxCos[par]) {
            maxCos[par] = c;
            argMax[par] = d;
        }
        if (c < minCos[par]) {
            minCos[par] = c;
            argMin[par] = d;
        }
        bestMax[s] = maxCos[par];
        bestMin[s] = minCos[par];
        bestDMax[s] = argMax[par];
        bestDMin[s] = argMin[par];
    }

    double ans = -1e30;
    int bestZ = 1, bestD = 0;
    for (int z = 1; z <= n - 2; z++) {
        int s = n - z;
        double sh = sin(s / 2.0);
        double pairBest = 2.0 * sh * (sh > 0 ? bestMax[s] : bestMin[s]);
        double total = sin((double)z) + pairBest;
        if (total > ans) {
            ans = total;
            bestZ = z;
            bestD = sh > 0 ? bestDMax[s] : bestDMin[s];
        }
    }

    // Recompute the winning triple in long double for the final digits.
    int s = n - bestZ;
    int x = (s + bestD) / 2;
    int y = (s - bestD) / 2;
    ld exact = sinl((ld)x) + sinl((ld)y) + sinl((ld)bestZ);
    cout.setf(ios::fixed);
    cout << setprecision(9) << (double)exact << "\n";
    return 0;
}
