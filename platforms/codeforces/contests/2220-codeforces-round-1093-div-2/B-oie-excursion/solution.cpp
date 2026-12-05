#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long m;
        cin >> n >> m;

        long long mx = 1, cnt = 0;
        long long prev = -1;

        for (int i = 0; i < n; i++) {
            long long x;
            cin >> x;
            if (i == 0 || x != prev) {
                cnt = 1;
                prev = x;
            } else {
                cnt++;
            }
            mx = max(mx, cnt);
        }

        cout << (mx < m ? "YES\n" : "NO\n");
    }
    return 0;
}