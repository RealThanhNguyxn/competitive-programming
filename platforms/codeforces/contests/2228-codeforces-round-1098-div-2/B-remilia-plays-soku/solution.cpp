#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long n, x1, x2, k;
    if (!(cin >> n >> x1 >> x2 >> k)) return;
    if (n <= 3) {
        cout << 1 << "\n";
        return;
    }
    long long d = abs(x1 - x2);
    d = min(d, n - d);
    cout << d + k << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (cin >> T) {
        while (T--) {
            solve();
        }
    }
    return 0;
}
