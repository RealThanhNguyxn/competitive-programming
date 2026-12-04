#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int64 A, B, C;
        cin >> A >> B >> C;
        int64 area2;
        int64 mn = min(A, B), mx = max(A, B);
        if (C <= 0) area2 = 0;
        else if (C <= mn) area2 = C * C;
        else if (C <= mx) area2 = 2 * mn * C - mn * mn;
        else if (C < A + B) area2 = 2 * A * B - (A + B - C) * (A + B - C);
        else area2 = 2 * A * B;
        int64 num = area2, den = 2 * A * B;
        int64 g = gcd(num, den);
        cout << num / g << "/" << den / g << "\n";
    }
    return 0;
}
