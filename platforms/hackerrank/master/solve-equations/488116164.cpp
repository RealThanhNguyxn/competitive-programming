#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

int64 egcd(int64 a, int64 b, int64& x, int64& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int64 x1, y1;
    int64 g = egcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return g;
}

int64 floorDiv(int64 p, int64 q) {  // q > 0
    int64 d = p / q;
    if (p % q != 0 && p < 0) d--;
    return d;
}

int64 ceilDiv(int64 p, int64 q) {  // q > 0
    int64 d = p / q;
    if (p % q != 0 && p > 0) d++;
    return d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    if (!(cin >> q)) return 0;
    while (q--) {
        int64 a, b, c;
        cin >> a >> b >> c;
        int64 g = std::gcd(a, b);
        int64 ap = a / g, bp = b / g, cp = c / g;
        // Particular solution: x0 = cp * ap^{-1} (mod bp), in [0, bp).
        int64 x0 = 0;
        if (bp > 1) {
            int64 inv, dummy;
            egcd(ap, bp, inv, dummy);
            inv %= bp;
            if (inv < 0) inv += bp;
            x0 = (int64)((i128)(cp % bp) * inv % bp);
        }
        int64 y0 = (c - a * x0) / b;
        // General solution: x = x0 + bp*t, y = y0 - ap*t. Need x > 0.
        int64 tMin = ceilDiv(1 - x0, bp);
        // f(t) = x^2 + y^2 is quadratic; vertex at t* = (ap*y0 - bp*x0)/(ap^2+bp^2).
        int64 num = ap * y0 - bp * x0;
        int64 den = ap * ap + bp * bp;
        int64 tFloor = floorDiv(num, den);
        int64 bestT = tMin;
        i128 bestF = -1;
        for (int64 t = max(tMin, tFloor - 1); t <= max(tMin, tFloor + 2); t++) {
            int64 x = x0 + bp * t;
            int64 y = y0 - ap * t;
            i128 f = (i128)x * x + (i128)y * y;
            if (bestF < 0 || f < bestF) {
                bestF = f;
                bestT = t;
            }
        }
        // Ties keep the smaller t, i.e. the smaller x.
        int64 x = x0 + bp * bestT;
        int64 y = y0 - ap * bestT;
        cout << x << ' ' << y << "\n";
    }
    return 0;
}
