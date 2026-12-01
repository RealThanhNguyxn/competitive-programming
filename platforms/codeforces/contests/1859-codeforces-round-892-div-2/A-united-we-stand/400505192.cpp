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
        vector<long long> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        sort(a.begin(), a.end());
        long long mx = a.back();
        vector<long long> b, c;
        for (long long x : a) {
            if (x == mx) c.push_back(x);
            else b.push_back(x);
        }
        if (b.empty()) {
            cout << -1 << "\n";
            continue;
        }
        cout << b.size() << " " << c.size() << "\n";
        for (size_t i = 0; i < b.size(); i++) {
            if (i) cout << ' ';
            cout << b[i];
        }
        cout << "\n";
        for (size_t i = 0; i < c.size(); i++) {
            if (i) cout << ' ';
            cout << c[i];
        }
        cout << "\n";
    }
    return 0;
}