#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    int mx = *max_element(a.begin(), a.end());
    int cnt = 0;
    for (int x : a) if (x == mx) cnt++;

    cout << cnt << "\n";
    return 0;
}
