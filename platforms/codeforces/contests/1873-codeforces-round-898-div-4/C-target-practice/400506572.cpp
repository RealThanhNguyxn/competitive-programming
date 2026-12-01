#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long ans = 0;
        for (int i = 0; i < 10; i++) {
            string s;
            cin >> s;
            for (int j = 0; j < 10; j++) {
                if (s[j] == 'X') {
                    ans += min(min(i, j), min(9 - i, 9 - j)) + 1;
                }
            }
        }
        cout << ans << "\n";
    }
    return 0;
}