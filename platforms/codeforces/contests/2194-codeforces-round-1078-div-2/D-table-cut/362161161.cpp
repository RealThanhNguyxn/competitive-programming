#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> a(n, vector<int>(m));
        vector<int> col(m, 0);
        long long S = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cin >> a[i][j];
                S += a[i][j];
                col[j] += a[i][j];
            }
        }

        long long target = S / 2;                 // floor(S/2)
        long long best = (S / 2) * ((S + 1) / 2); // floor * ceil

        // find first column y where prefix >= target
        long long pref = 0;
        int y = 0; // 0-based column index
        while (y < m && pref + col[y] < target) {
            pref += col[y];
            y++;
        }

        string path;
        if (target == 0) {
            // any cut works; output simple
            path.append(n, 'D');
            path.append(m, 'R');
            cout << best << "\n" << path << "\n";
            continue;
        }

        // Now y is the column where we reach or exceed target (must exist if target>0)
        if (pref + col[y] == target) {
            // take full first (y+1) columns
            path.append(y + 1, 'R');
            path.append(n, 'D');
            path.append(m - (y + 1), 'R');
        } else {
            long long need = target - pref; // need ones from column y
            // find x such that rows (x+1..n) in column y contain exactly need ones
            long long cnt = 0;
            int x = 0; // number of D before the special R (0..n-1)
            for (int i = n - 1; i >= 0; i--) {
                cnt += a[i][y];
                if (cnt == need) {
                    x = i; // after going down x steps, we are at row x (0-based), take below => i is first included row
                    break;
                }
            }
            // We need D^x, where x is number of rows above i => x = i (0-based)
            // because rows included are (i..n-1), boundary goes right at row i.
            path.append(y, 'R');        // R^(y)
            path.append(x, 'D');        // D^x
            path.push_back('R');        // take the lower part of column y
            path.append(n - x, 'D');    // remaining downs
            path.append(m - (y + 1), 'R'); // remaining rights
        }

        cout << best << "\n" << path << "\n";
    }
    return 0;
}
