#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        cout << 2;
        for (int x = n; x >= 3; --x) {
            cout << ' ' << x;
        }
        cout << ' ' << 1 << '\n';
    }

    return 0;
}