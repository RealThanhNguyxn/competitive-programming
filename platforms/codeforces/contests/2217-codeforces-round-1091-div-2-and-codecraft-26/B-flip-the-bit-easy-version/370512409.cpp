#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k; // k = 1 in easy version

        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        int p;
        cin >> p;

        int x = a[p];

        int cntL = 0, cntR = 0;

        // Count bad segments on the left: [1 .. p-1]
        for (int i = 1; i < p; ) {
            if (a[i] == x) {
                i++;
                continue;
            }
            cntL++;
            while (i < p && a[i] != x) i++;
        }

        // Count bad segments on the right: [p+1 .. n]
        for (int i = p + 1; i <= n; ) {
            if (a[i] == x) {
                i++;
                continue;
            }
            cntR++;
            while (i <= n && a[i] != x) i++;
        }

        cout << 2 * max(cntL, cntR) << '\n';
    }

    return 0;
}