#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;

        vector<int> a(n), b(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        for (int i = 0; i < n; ++i) cin >> b[i];

        vector<int> cntOrig(n + 1, 0), cntForced(n + 1, 0);
        bool ok = true;

        for (int r = 0; r < k && ok; ++r) {
            vector<int> pos;
            for (int i = r; i < n; i += k) pos.push_back(i);

            bool constant = true;
            for (int j = 1; j < (int)pos.size(); ++j) {
                if (a[pos[j]] != a[pos[0]]) {
                    constant = false;
                    break;
                }
            }

            if (!constant) {
                // Entire chain is forced to match a
                for (int p : pos) {
                    if (b[p] != -1 && b[p] != a[p]) {
                        ok = false;
                        break;
                    }
                }
            } else {
                int v = a[pos[0]];
                cntOrig[v]++;

                int forced = -1;
                for (int p : pos) {
                    if (b[p] != -1) {
                        if (forced == -1) forced = b[p];
                        else if (forced != b[p]) {
                            ok = false;
                            break;
                        }
                    }
                }
                if (!ok) break;
                if (forced != -1) cntForced[forced]++;
            }
        }

        for (int x = 1; x <= n && ok; ++x) {
            if (cntForced[x] > cntOrig[x]) ok = false;
        }

        cout << (ok ? "YES\n" : "NO\n");
    }

    return 0;
}