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
        vector<long long> b(n);
        for (int i = 0; i < n; i++) cin >> b[i];
        vector<long long> a;
        a.push_back(b[0]);
        for (int i = 1; i < n; i++) {
            if (b[i] >= b[i-1]) a.push_back(b[i]);
            else {
                a.push_back(b[i]);
                a.push_back(b[i]);
            }
        }
        cout << a.size() << "\n";
        for (size_t i = 0; i < a.size(); i++) {
            if (i) cout << ' ';
            cout << a[i];
        }
        cout << "\n";
    }
    return 0;
}