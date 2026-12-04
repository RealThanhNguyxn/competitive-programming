#include <bits/stdc++.h>
using namespace std;
using ld = long double;
using int64 = long long;

struct Pt {
    ld x, y;
};

struct Circle {
    ld cx, cy, r;
};

// Locus |P - K| = a |P - B| with a > 1: Apollonius circle (or a point if K == B).
bool apollonius(int64 kx, int64 ky, int64 bx, int64 by, int64 a, Circle& c, Pt& pointLocus) {
    if (kx == bx && ky == by) {
        pointLocus = {(ld)kx, (ld)ky};
        return false;  // locus is a single point
    }
    ld a2 = (ld)a * (ld)a;
    c.cx = (a2 * (ld)bx - (ld)kx) / (a2 - 1.0L);
    c.cy = (a2 * (ld)by - (ld)ky) / (a2 - 1.0L);
    ld dx = (ld)kx - (ld)bx, dy = (ld)ky - (ld)by;
    c.r = (ld)a * sqrtl(dx * dx + dy * dy) / (a2 - 1.0L);
    return true;
}

bool satisfiesPoint(int64 px, int64 py, int64 kx, int64 ky, int64 bx, int64 by, int64 a) {
    int64 dK = (px - kx) * (px - kx) + (py - ky) * (py - ky);
    int64 dB = (px - bx) * (px - bx) + (py - by) * (py - by);
    return dK == a * a * dB;
}

ld dist2(const Pt& p, const Pt& q) {
    ld dx = p.x - q.x, dy = p.y - q.y;
    return dx * dx + dy * dy;
}

string formatCoord(ld v) {
    // Push exact half-hundredths away from zero, then round to 2 decimals.
    if (v > 0) v += 1e-12L;
    if (v < 0) v -= 1e-12L;
    if (fabsl(v) < 0.005L) v = 0.0L;
    ostringstream oss;
    oss.setf(ios::fixed);
    oss << setprecision(2) << (double)v;
    return oss.str();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 a, b;
    if (!(cin >> a >> b)) return 0;
    int64 kx, ky, bx, by, jx, jy, jax, jay;
    cin >> kx >> ky >> bx >> by >> jx >> jy >> jax >> jay;

    Circle c1, c2;
    Pt p1, p2;
    bool isCircle1 = apollonius(kx, ky, bx, by, a, c1, p1);
    bool isCircle2 = apollonius(jx, jy, jax, jay, b, c2, p2);

    vector<Pt> sols;
    const ld EPS = 1e-12L;
    if (!isCircle1 && !isCircle2) {
        if (kx == jx && ky == jy) sols.push_back(p1);
    } else if (!isCircle1) {
        if (satisfiesPoint(kx, ky, jx, jy, jax, jay, b)) sols.push_back(p1);
    } else if (!isCircle2) {
        if (satisfiesPoint(jx, jy, kx, ky, bx, by, a)) sols.push_back(p2);
    } else {
        ld dx = c2.cx - c1.cx, dy = c2.cy - c1.cy;
        ld d = sqrtl(dx * dx + dy * dy);
        if (d < EPS && fabsl(c1.r - c2.r) < EPS) {
            // Coincident circles: minimum x, then minimum y.
            sols.push_back({c1.cx - c1.r, c1.cy});
        } else if (d > EPS && d <= c1.r + c2.r + EPS && d >= fabsl(c1.r - c2.r) - EPS) {
            ld t = (d * d + c1.r * c1.r - c2.r * c2.r) / (2.0L * d);
            ld h2 = c1.r * c1.r - t * t;
            ld h = h2 <= 0 ? 0.0L : sqrtl(h2);
            ld mx = c1.cx + t * dx / d;
            ld my = c1.cy + t * dy / d;
            ld ox = -dy / d * h;
            ld oy = dx / d * h;
            sols.push_back({mx + ox, my + oy});
            if (h > EPS) sols.push_back({mx - ox, my - oy});
        }
    }

    if (sols.empty()) {
        cout << "Impossible!\n";
        return 0;
    }
    sort(sols.begin(), sols.end(), [&](const Pt& p, const Pt& q) {
        if (fabsl(p.x - q.x) > 1e-12L) return p.x < q.x;
        return p.y < q.y;
    });
    cout << formatCoord(sols[0].x) << ' ' << formatCoord(sols[0].y) << "\n";
    return 0;
}
