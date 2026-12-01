#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int h, m;
        cin >> h >> m;
        cout << 1440 - h * 60 - m << "\n";
    }
    return 0;
}