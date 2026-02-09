#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long s, t, a, b;
    int m, n;
    cin >> s >> t;
    cin >> a >> b;
    cin >> m >> n;

    long long cntA = 0, cntO = 0;

    for (int i = 0; i < m; i++) {
        long long d; cin >> d;
        long long pos = a + d;
        if (s <= pos && pos <= t) cntA++;
    }
    for (int i = 0; i < n; i++) {
        long long d; cin >> d;
        long long pos = b + d;
        if (s <= pos && pos <= t) cntO++;
    }

    cout << cntA << "\n" << cntO << "\n";
    return 0;
}
