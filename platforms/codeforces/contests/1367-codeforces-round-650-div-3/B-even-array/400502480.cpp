#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        int A = 0, B = 0;
        for (int i = 0; i < n; i++) {
            int x; cin >> x;
            if (i % 2 == 0 && x % 2 == 1) A++;
            if (i % 2 == 1 && x % 2 == 0) B++;
        }
        if (A != B) cout << -1 << "\n";
        else cout << A << "\n";
    }
    return 0;
}