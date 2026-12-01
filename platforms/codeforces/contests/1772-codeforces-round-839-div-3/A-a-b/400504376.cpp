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
        int ans = (s[0] - '0') + (s[2] - '0');
        cout << ans << "\n";
    }
    return 0;
}