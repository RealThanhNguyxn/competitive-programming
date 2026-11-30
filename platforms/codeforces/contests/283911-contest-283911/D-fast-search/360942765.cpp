#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());

    int k;
    cin >> k;
    while (k--) {
        long long l, r;
        cin >> l >> r;
        int left = int(lower_bound(a.begin(), a.end(), l) - a.begin());
        int right = int(upper_bound(a.begin(), a.end(), r) - a.begin());
        cout << (right - left) << (k ? ' ' : '\n');
    }
    return 0;
}
