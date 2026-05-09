#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string s;
        s.reserve(n);
        while ((int)s.size() < n) {
            string t;
            if (!(cin >> t)) return 0;
            for (char c : t) {
                if ((int)s.size() == n) break;
                s.push_back(c);
            }
        }
        int o = 0;
        for (char c : s) {
            if (c != '(' && c != ')') {
                o = -1;
                break;
            }
            if (c == '(') o++;
        }
        if (o < 0) {
            cout << "NO\n";
            continue;
        }
        cout << (2 * o == n ? "YES\n" : "NO\n");
    }
    return 0;
}
