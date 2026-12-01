#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        int cnt = 0, mx = 0, cur = 0;
        for (char c : s) {
            if (c == '.') {
                cnt++;
                cur++;
                mx = max(mx, cur);
            } else {
                cur = 0;
            }
        }
        if (mx >= 3) cout << 2 << "\n";
        else cout << cnt << "\n";
    }
    return 0;
}