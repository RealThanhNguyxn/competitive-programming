#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string x;
        cin >> n >> x;

        bool ok = true;

        int start = 0; // 0-based index where pair-checking starts
        if (n % 2 == 1) {
            // First character must be 'a'
            if (x[0] == 'b') ok = false;
            start = 1;
        }

        for (int i = start; ok && i + 1 < n; i += 2) {
            char c1 = x[i], c2 = x[i + 1];
            if (c1 != '?' && c2 != '?' && c1 == c2) {
                ok = false;
            }
        }

        cout << (ok ? "YES" : "NO") << '\n';
    }

    return 0;
}