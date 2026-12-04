#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int w, h;
    if (!(cin >> w >> h)) return 0;
    int64 xc, yc, r;
    cin >> xc >> yc >> r;
    int64 x1, y1, x3, y3;
    cin >> x1 >> y1 >> x3 >> y3;

    // Square with opposite corners (x1,y1), (x3,y3). With D = (x3-x1, y3-y1),
    // P = (-(y3-y1), x3-x1) and q = 2*(p - center), p is inside iff
    // |q . D| + |q . P| <= |D|^2 (the square is a diamond in (D, P) coordinates).
    int64 dx = x3 - x1, dy = y3 - y1;
    int64 dSq = dx * dx + dy * dy;

    for (int y = 0; y < h; y++) {
        string row;
        row.reserve(w);
        for (int x = 0; x < w; x++) {
            bool black = false;
            int64 cdx = x - xc, cdy = y - yc;
            if (cdx * cdx + cdy * cdy <= r * r) black = true;
            if (!black) {
                int64 qx = 2LL * x - x1 - x3;
                int64 qy = 2LL * y - y1 - y3;
                if (dSq == 0) {
                    black = (qx == 0 && qy == 0);
                } else {
                    int64 dotD = qx * dx + qy * dy;
                    int64 dotP = qx * (-dy) + qy * dx;
                    if (llabs(dotD) + llabs(dotP) <= dSq) black = true;
                }
            }
            row.push_back(black ? '#' : '.');
        }
        cout << row << "\n";
    }
    return 0;
}
