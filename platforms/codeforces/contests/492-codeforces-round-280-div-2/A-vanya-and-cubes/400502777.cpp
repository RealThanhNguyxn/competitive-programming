#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    int total = 0, h = 0;
    for (int i = 1; ; i++) {
        int need = i * (i + 1) / 2;
        if (total + need > n) break;
        total += need;
        h++;
    }
    cout << h << "\n";
    return 0;
}