#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, r;
    if (!(cin >> k >> r)) return 0;
    for (int i = 1; i <= 10; i++) {
        int d = (i * k) % 10;
        if (d == 0 || d == r) {
            cout << i << "\n";
            return 0;
        }
    }
    return 0;
}