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
        int cntA = 0;
        for (char c : s) if (c == 'A') cntA++;
        cout << (cntA > 2 ? 'A' : 'B') << "\n";
    }
    return 0;
}