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

        vector<int> a(k + 1);
        for (int i = 1; i <= k; i++) cin >> a[i]; // not actually needed

        vector<int> b(n + 1);
        for (int i = 1; i <= n; i++) cin >> b[i];

        vector<int> ops;

        for (int level = k; level >= 1; level--) {
            for (int i = 1; i <= n; i++) {
                if (b[i] == level) {
                    while (b[i] <= k) {
                        ops.push_back(i);
                        b[i]++;
                    }
                }
            }
        }

        cout << ops.size() << '\n';
        if (!ops.empty()) {
            for (int i = 0; i < (int)ops.size(); i++) {
                if (i) cout << ' ';
                cout << ops[i];
            }
            cout << '\n';
        }
    }

    return 0;
}