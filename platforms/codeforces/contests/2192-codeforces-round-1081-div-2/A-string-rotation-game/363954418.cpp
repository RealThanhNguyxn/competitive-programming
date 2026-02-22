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

        int blocks = 1;
        bool hasEqualAdjacent = false;

        for (int i = 1; i < n; ++i) {
            if (s[i] != s[i - 1]) blocks++;
            else hasEqualAdjacent = true;
        }

        int ans = blocks;
        if (s.front() != s.back() && hasEqualAdjacent) {
            ans++;
        }

        cout << ans << '\n';
    }

    return 0;
}