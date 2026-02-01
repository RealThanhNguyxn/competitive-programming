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
        // lower_bound gives first position with value >= x
        int pos = int(lower_bound(a.begin(), a.end(), x) - a.begin()) + 1; // 1-based
        if (pos == n + 1) cout << n + 1 << "\n";
        else cout << pos << "\n";
    }
    return 0;
}
