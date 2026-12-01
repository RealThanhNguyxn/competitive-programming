#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        string s;
        cin >> s;
        int d = s[0] - '0';
        int len = (int)s.size();
        int ans = (d - 1) * 10 + len * (len + 1) / 2;
        cout << ans << "\n";
    }
    return 0;
}