#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long n;
        cin >> n;
        long long m = n / 2;
        if (m % 2 == 1) {
            cout << "NO\n";
            continue;
        }
        cout << "YES\n";
        for (long long i = 1; i <= m; i++) cout << 2 * i << " ";
        for (long long i = 1; i < m; i++) cout << 2 * i - 1 << " ";
        cout << 3 * m - 1 << "\n";
    }
    return 0;
}