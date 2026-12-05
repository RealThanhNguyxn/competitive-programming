#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<vector<int>> a(4);
    for (int i = 0; i < 4; i++) {
        int n;
        cin >> n;
        a[i].resize(n);
        for (int j = 0; j < n; j++) cin >> a[i][j];
        sort(a[i].begin(), a[i].end());
    }

    array<int,4> idx = {0,0,0,0};
    array<int,4> best = {a[0][0], a[1][0], a[2][0], a[3][0]};
    int bestDiff = INT_MAX;

    while (true) {
        int v0 = a[0][idx[0]];
        int v1 = a[1][idx[1]];
        int v2 = a[2][idx[2]];
        int v3 = a[3][idx[3]];

        int mn = min(min(v0, v1), min(v2, v3));
        int mx = max(max(v0, v1), max(v2, v3));

        int diff = mx - mn;
        if (diff < bestDiff) {
            bestDiff = diff;
            best = {v0, v1, v2, v3};
            if (bestDiff == 0) break; // can't get better
        }

        // advance the pointer that has the current minimum
        int which = 0;
        if (v1 == mn) which = 1;
        if (v2 == mn) which = 2;
        if (v3 == mn) which = 3;

        idx[which]++;
        if (idx[which] >= (int)a[which].size()) break; // can't continue
    }

    cout << best[0] << " " << best[1] << " " << best[2] << " " << best[3] << "\n";
    return 0;
}
