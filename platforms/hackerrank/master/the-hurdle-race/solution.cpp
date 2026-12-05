#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    int mx = 0;
    for (int i = 0; i < n; i++) {
        int h;
        cin >> h;
        mx = max(mx, h);
    }

    cout << max(0, mx - k) << "\n";
    return 0;
}
