#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        vector<int> p(n + 1), used(n + 1, 0);

        p[n] = 1;
        used[1] = 1;

        for (int i = 2; i <= n - 1; ++i) {
            p[i] = (i ^ 1);
            used[p[i]] = 1;
        }

        for (int x = 1; x <= n; ++x) {
            if (!used[x]) {
                p[1] = x;
                break;
            }
        }

        for (int i = 1; i <= n; ++i) {
            cout << p[i] << (i == n ? '\n' : ' ');
        }
    }

    return 0;
}