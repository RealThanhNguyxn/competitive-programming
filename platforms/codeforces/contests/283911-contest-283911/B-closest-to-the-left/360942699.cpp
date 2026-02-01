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
        // upper_bound gives first position with value > x
        int pos = int(upper_bound(a.begin(), a.end(), x) - a.begin());
        // pos is number of elements <= x, also equals 1-based max index, or 0 if none
        cout << pos << "\n";
    }
    return 0;
}
