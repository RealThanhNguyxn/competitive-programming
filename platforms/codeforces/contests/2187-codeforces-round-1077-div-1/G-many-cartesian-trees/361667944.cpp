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

        const int INF = n + 1;
        vector<int> fa_mn(n + 1, INF), fa_mx(n + 1, 0);
        vector<int> son_mn(n + 1, INF), son_mx(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            string s;
            cin >> s;
            for (int j = 1; j <= n; j++) {
                if (i == j) continue;
                if (s[j - 1] == '1') {
                    // edge (child=i, parent=j)
                    fa_mn[i] = min(fa_mn[i], j);
                    fa_mx[i] = max(fa_mx[i], j);
                    son_mn[j] = min(son_mn[j], i);
                    son_mx[j] = max(son_mx[j], i);
                }
            }
        }

        vector<int> q(n + 1, 0);
        int p = n;
        for (int val = n; val >= 1; val--) {
            q[p] = val;
            if (val == 1) break;

            int mn = son_mn[p], mx = son_mx[p];
            // valid input guarantees mn/mx exist for val>1
            if (mx < p) {
                p = mn;
            } else if (mn > p) {
                p = mx;
            } else {
                // mn < p < mx
                if (fa_mx[mn] <= p) p = mn;
                else p = mx;
            }
        }

        for (int i = 1; i <= n; i++) {
            cout << q[i] << (i == n ? '\n' : ' ');
        }
    }
    return 0;
}
