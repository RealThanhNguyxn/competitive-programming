#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<int> p(n), d(n), pos(n + 1);
        for (int i = 0; i < n; ++i) {
            cin >> p[i];
            pos[p[i]] = i;
        }
        for (int i = 0; i < n; ++i) cin >> d[i];

        vector<int> ord;  // indices in increasing order of q
        bool ok = true;

        for (int val = n; val >= 1; --val) {
            int i = pos[val];

            int m = 0;
            for (int idx : ord) {
                if (idx > i) ++m;
            }

            if (d[i] > m) {
                ok = false;
                break;
            }

            int needBefore = m - d[i]; // number of (idx > i) that must be before i

            int insertPos = 0;
            if (needBefore == 0) {
                insertPos = 0;
            } else {
                int seen = 0;
                insertPos = (int)ord.size();
                for (int k = 0; k < (int)ord.size(); ++k) {
                    if (ord[k] > i) {
                        ++seen;
                        if (seen == needBefore) {
                            insertPos = k + 1;
                            break;
                        }
                    }
                }
            }

            ord.insert(ord.begin() + insertPos, i);
        }

        if (!ok) {
            cout << -1 << '\n';
            continue;
        }

        vector<int> q(n);
        for (int rank = 0; rank < n; ++rank) {
            q[ord[rank]] = rank + 1;
        }

        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << q[i];
        }
        cout << '\n';
    }

    return 0;
}