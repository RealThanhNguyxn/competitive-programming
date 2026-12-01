#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        for (int i = 0; i < n; i++) cin >> b[i];
        sort(a.begin(), a.end());
        sort(b.begin(), b.end(), greater<int>());
        for (int i = 0; i < k && i < n; i++) {
            if (b[i] > a[i]) swap(a[i], b[i]);
            else break;
        }
        long long sum = 0;
        for (int x : a) sum += x;
        cout << sum << "\n";
    }
    return 0;
}