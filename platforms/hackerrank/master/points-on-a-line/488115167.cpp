#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> xs(n), ys(n);
    for (int i = 0; i < n; i++) cin >> xs[i] >> ys[i];
    bool sameX = true, sameY = true;
    for (int i = 1; i < n; i++) {
        if (xs[i] != xs[0]) sameX = false;
        if (ys[i] != ys[0]) sameY = false;
    }
    cout << (sameX || sameY ? "YES" : "NO") << "\n";
    return 0;
}
