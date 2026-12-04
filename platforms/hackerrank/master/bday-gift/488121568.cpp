#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    int64 total = 0;
    for (int i = 0; i < n; i++) {
        int64 x;
        cin >> x;
        total += x;
    }
    cout << total / 2 << "." << (total % 2 ? 5 : 0) << "\n";
    return 0;
}
