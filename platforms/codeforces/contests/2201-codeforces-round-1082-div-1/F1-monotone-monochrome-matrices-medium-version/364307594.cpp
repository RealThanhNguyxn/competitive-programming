#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, q;
        cin >> n >> q;

        vector<int> degR(n + 1, 0), degC(n + 1, 0);
        vector<int> h(n + 1, 0);          // h[k] = #rows with degree >= k, k=1..n
        vector<int> diff(n + 1, 0);       // diff[v] = freqColDeg[v] - freqHVal[v]
        int bad = 0;                      // number of v with diff[v] != 0

        auto updDiff = [&](int v, int delta) {
            bool wasZero = (diff[v] == 0);
            diff[v] += delta;
            bool nowZero = (diff[v] == 0);
            if (wasZero && !nowZero) ++bad;
            if (!wasZero && nowZero) --bad;
        };

        // Initially:
        // - all column degrees are 0 => freqColDeg[0] = n
        // - all h[k] = 0 for k=1..n => freqHVal[0] = n
        // => diff is all zeros already, bad = 0

        while (q--) {
            int r, c;
            cin >> r >> c;

            // 1) Row update: degR[r] : d -> d+1
            int d = degR[r];
            int k = d + 1;        // only h[k] changes
            int oldH = h[k];      // h[k] will become oldH + 1

            // Histogram of h-values changes: one value oldH -> oldH+1
            // freqHVal[oldH]--  => diff[oldH]++
            // freqHVal[oldH+1]++=> diff[oldH+1]--
            updDiff(oldH, +1);
            updDiff(oldH + 1, -1);

            h[k]++;
            degR[r]++;

            // 2) Column update: degC[c] : x -> x+1
            int x = degC[c];

            // Histogram of column degrees changes: x -> x+1
            // freqColDeg[x]--    => diff[x]--
            // freqColDeg[x+1]++  => diff[x+1]++
            updDiff(x, -1);
            updDiff(x + 1, +1);

            degC[c]++;

            cout << (bad == 0 ? "YES\n" : "NO\n");
        }
    }

    return 0;
}