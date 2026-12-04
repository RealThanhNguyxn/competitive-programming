#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

struct Point {
    int64 x, y, z;
};

Point sub(const Point& a, const Point& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

int64 dot(const Point& a, const Point& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Point cross(const Point& a, const Point& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        Point p[4];
        for (int i = 0; i < 4; i++) cin >> p[i].x >> p[i].y >> p[i].z;
        Point u = sub(p[1], p[0]);
        Point v = sub(p[2], p[0]);
        Point w = sub(p[3], p[0]);
        int64 volume6 = dot(u, cross(v, w));
        cout << (volume6 == 0 ? "YES" : "NO") << "\n";
    }
    return 0;
}
