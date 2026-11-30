#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    vector<int> taken(n + 1, 0);
    bool ok = true;

    for (int i = 0; i < n; i++) {
        if (!(n - i - 1 <= a[i] && a[i] <= n)) ok = false;
        if (i > 0 && a[i] > a[i - 1]) ok = false;
        if (!ok) break;
        taken[a[i]] = 1;
    }

    if (!ok) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n";
    const int INF = 1000000000;

    int ptr = n;   // next candidate filler
    int prev = n;  // pretend a[-1] = n

    for (int i = 0; i < n; i++) {
        if (prev > a[i]) {
            cout << INF;
        } else {
            ptr--;
            while (taken[ptr]) ptr--;
            cout << ptr;
        }
        cout << (i + 1 == n ? '\n' : ' ');
        prev = a[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}