#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

struct Point {
    int64 x, y;
};

int64 cross(const Point& o, const Point& a, const Point& b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

int sign(int64 v) {
    return (v > 0) - (v < 0);
}

bool onSegment(const Point& p, const Point& q, const Point& r) {
    // q collinear with p-r; check q lies within the bounding box.
    return min(p.x, r.x) <= q.x && q.x <= max(p.x, r.x) &&
           min(p.y, r.y) <= q.y && q.y <= max(p.y, r.y);
}

bool segmentsIntersect(const Point& p1, const Point& p2, const Point& p3, const Point& p4) {
    int o1 = sign(cross(p1, p2, p3));
    int o2 = sign(cross(p1, p2, p4));
    int o3 = sign(cross(p3, p4, p1));
    int o4 = sign(cross(p3, p4, p2));
    if (o1 != o2 && o3 != o4) return true;
    if (o1 == 0 && onSegment(p1, p3, p2)) return true;
    if (o2 == 0 && onSegment(p1, p4, p2)) return true;
    if (o3 == 0 && onSegment(p3, p1, p4)) return true;
    if (o4 == 0 && onSegment(p3, p2, p4)) return true;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        Point p1, p2, m;
        cin >> p1.x >> p1.y >> p2.x >> p2.y >> m.x >> m.y;
        Point origin{0, 0};
        bool blocked = segmentsIntersect(origin, m, p1, p2);
        cout << (blocked ? "NO" : "YES") << "\n";
    }
    return 0;
}
