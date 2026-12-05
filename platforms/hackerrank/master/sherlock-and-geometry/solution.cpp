#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

struct Pt {
    int64 x, y;
};

i128 cross(const Pt& o, const Pt& a, const Pt& b) {
    return (i128)(a.x - o.x) * (b.y - o.y) - (i128)(a.y - o.y) * (b.x - o.x);
}

int sign(i128 v) {
    return (v > 0) - (v < 0);
}

// Is dist(p, segment ab)^2 <= r^2 ?
bool segDistLe(const Pt& p, const Pt& a, const Pt& b, int64 r) {
    i128 r2 = (i128)r * r;
    int64 dx = b.x - a.x, dy = b.y - a.y;
    int64 px = p.x - a.x, py = p.y - a.y;
    i128 len2 = (i128)dx * dx + (i128)dy * dy;
    i128 dot = (i128)px * dx + (i128)py * dy;
    if (dot <= 0) {
        return (i128)px * px + (i128)py * py <= r2;
    }
    if (dot >= len2) {
        int64 qx = p.x - b.x, qy = p.y - b.y;
        return (i128)qx * qx + (i128)qy * qy <= r2;
    }
    i128 cr = (i128)dx * py - (i128)dy * px;
    return cr * cr <= r2 * len2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        Pt c;
        int64 r;
        cin >> c.x >> c.y >> r;
        Pt v[3];
        for (auto& p : v) cin >> p.x >> p.y;
        i128 r2 = (i128)r * r;
        i128 dmax2 = 0;
        for (auto& p : v) {
            int64 dx = p.x - c.x, dy = p.y - c.y;
            dmax2 = max(dmax2, (i128)dx * dx + (i128)dy * dy);
        }
        // The circumference must meet the triangle boundary: some edge has
        // points at distance <= r and >= r from the center.
        bool dminLe = false;
        for (int i = 0; i < 3 && !dminLe; i++)
            dminLe = segDistLe(c, v[i], v[(i + 1) % 3], r);
        bool yes = dminLe && r2 <= dmax2;
        cout << (yes ? "YES" : "NO") << "\n";
    }
    return 0;
}
