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
        int n = (int)s.size();
        if (n % 2 == 1) {
            cout << "NO\n";
        } else {
            string a = s.substr(0, n / 2);
            string b = s.substr(n / 2);
            cout << (a == b ? "YES\n" : "NO\n");
        }
    }
    return 0;
}