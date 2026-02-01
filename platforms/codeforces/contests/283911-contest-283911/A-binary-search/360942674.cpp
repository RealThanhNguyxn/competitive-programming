#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    while (k--) {
        long long x;
        cin >> x;
        int l = 0, r = n - 1;
        bool ok = false;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (a[mid] == x) { ok = true; break; }
            if (a[mid] < x) l = mid + 1;
            else r = mid - 1;
        }
        cout << (ok ? "YES" : "NO") << "\n";
    }
    return 0;
}
