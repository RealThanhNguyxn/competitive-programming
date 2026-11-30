#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;

        vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        for (int i = 0; i < n; i++) cin >> b[i];

        int L = n - k;   // 0-based start of middle segment
        int R = k - 1;   // 0-based end of middle segment

        bool ok = true;

        vector<char> allowed(n + 1, 0), used(n + 1, 0);

        if (L <= R) {
            for (int i = L; i <= R; i++) {
                allowed[a[i]] = 1;
            }
        }

        for (int i = 0; i < n && ok; i++) {
            bool inMiddle = (L <= i && i <= R);

            if (!inMiddle) {
                // Forced position
                if (b[i] != -1 && b[i] != a[i]) {
                    ok = false;
                }
            } else {
                // Flexible middle: must be a permutation of a[L..R]
                if (b[i] != -1) {
                    if (!allowed[b[i]] || used[b[i]]) {
                        ok = false;
                    } else {
                        used[b[i]] = 1;
                    }
                }
            }
        }

        cout << (ok ? "YES\n" : "NO\n");
    }

    return 0;
}