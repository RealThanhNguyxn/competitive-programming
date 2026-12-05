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
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            int a;
            cin >> a;
            if ((a & 1) != ((i + 1) & 1)) cnt++;
        }
        cout << ((cnt == 0 || cnt == n) ? "YES\n" : "NO\n");
    }
    return 0;
}
