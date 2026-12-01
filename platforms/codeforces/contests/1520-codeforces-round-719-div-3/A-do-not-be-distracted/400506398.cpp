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
        bool seen[26] = {false};
        bool ok = true;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'A';
            if (i == 0 || s[i] != s[i - 1]) {
                if (seen[c]) { ok = false; break; }
                seen[c] = true;
            }
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}