#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string target = "Timur";
    sort(target.begin(), target.end());
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        if (n != 5) {
            cout << "NO\n";
            continue;
        }
        sort(s.begin(), s.end());
        cout << (s == target ? "YES\n" : "NO\n");
    }
    return 0;
}