#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        int cnt1 = 0;
        for (char c : s) cnt1 += (c == '1');
        if (cnt1 == 0) {
            cout << -1 << '\n';
            continue;
        }

        if (n == 1 && s == "1") {
            cout << 0 << '\n';
            continue;
        }

        int totalDiff = 2 * cnt1 - n; // #1 - #0

        bool prefPos = false, prefNonneg = false;
        int cur = 0;
        for (int i = 0; i < n; i++) {
            cur += (s[i] == '1') ? 1 : -1;
            if (cur > 0) prefPos = true;
            if (cur >= 0) prefNonneg = true;
        }

        bool sufPos = false, sufNonneg = false;
        cur = 0;
        for (int i = n - 1; i >= 0; i--) {
            cur += (s[i] == '1') ? 1 : -1;
            if (cur > 0) sufPos = true;
            if (cur >= 0) sufNonneg = true;
        }

        bool has11 = false;
        for (int i = 0; i + 1 < n; i++) {
            if (s[i] == '1' && s[i + 1] == '1') {
                has11 = true;
                break;
            }
        }

        int k;
        if (totalDiff >= 0) k = 1;
        else if (prefPos || sufPos || totalDiff == -1) k = 2;
        else if (prefNonneg || sufNonneg || has11) k = 3;
        else k = 4;

        cout << (n - 1 + k) << '\n';
    }
    return 0;
}
