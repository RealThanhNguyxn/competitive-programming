#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        string s;
        cin >> n >> s;

        int k = n / 2 - 1;          // number of chars to check
        bool hasClose = false;
        for (int i = 0; i < k; i++) {
            if (s[i] == ')') {
                hasClose = true;
                break;
            }
        }

        if (hasClose) cout << (n - 2) << "\n";
        else cout << -1 << "\n";
    }
    return 0;
}
