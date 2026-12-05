#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long x1, v1, x2, v2;
    cin >> x1 >> v1 >> x2 >> v2;

    long long dx = x2 - x1;
    long long dv = v1 - v2;

    if (dv == 0) {
        cout << (dx == 0 ? "YES" : "NO");
        return 0;
    }

    // Need t = dx / dv to be an integer and t >= 0
    if (dx % dv == 0) {
        long long t = dx / dv;
        cout << (t >= 0 ? "YES" : "NO");
    } else {
        cout << "NO";
    }
    return 0;
}
