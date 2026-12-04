#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

struct Pt {
    int64 x, y;
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
};

int64 cross(const Pt& a, const Pt& b) { return a.x * b.y - a.y * b.x; }
int64 dot(const Pt& a, const Pt& b) { return a.x * b.x + a.y * b.y; }
int sgn(int64 v) { return (v > 0) - (v < 0); }

int n;
vector<Pt> P;
int orientSign;

bool wedgeInside(int v, const Pt& d) {
    Pt prev = P[(v - 1 + n) % n];
    Pt next = P[(v + 1) % n];
    Pt e1 = P[v] - prev;
    Pt e2 = next - P[v];
    int64 c1 = orientSign * cross(e1, d);
    int64 c2 = orientSign * cross(e2, d);
    int64 turn = orientSign * cross(e1, e2);
    if (turn > 0) return c1 > 0 && c2 > 0;
    if (turn < 0) return c1 > 0 || c2 > 0;
    if (dot(e1, e2) > 0) return c1 > 0;
    return !(cross(e1, d) == 0 && dot(e1, d) < 0);
}

bool onSegment(const Pt& a, const Pt& b, const Pt& p) {
    if (cross(b - a, p - a) != 0) return false;
    return dot(p - a, p - b) <= 0;
}

bool segmentExterior(int i, int j) {
    Pt a = P[i], b = P[j];
    Pt d = b - a;
    if (wedgeInside(i, d)) return false;
    if (wedgeInside(j, {-d.x, -d.y})) return false;
    for (int t = 0; t < n; t++) {
        int u = t, v = (t + 1) % n;
        if (u == i || u == j || v == i || v == j) {
            int w = (u == i || u == j) ? v : u;
            if (w != i && w != j && onSegment(a, b, P[w])) {
                if (wedgeInside(w, d) || wedgeInside(w, {-d.x, -d.y})) return false;
            }
            continue;
        }
        Pt U = P[u], V = P[v];
        int o1 = sgn(cross(d, U - a));
        int o2 = sgn(cross(d, V - a));
        int o3 = sgn(cross(V - U, a - U));
        int o4 = sgn(cross(V - U, b - U));
        if (o1 * o2 < 0 && o3 * o4 < 0) return false;
        if (onSegment(a, b, U)) {
            if (wedgeInside(u, d) || wedgeInside(u, {-d.x, -d.y})) return false;
        }
        if (onSegment(a, b, V)) {
            if (wedgeInside(v, d) || wedgeInside(v, {-d.x, -d.y})) return false;
        }
    }
    return true;
}

bool sumDotPositive(const Pt& d1, const Pt& d2, const Pt& r) {
    int64 A = dot(d1, r);
    int64 B = dot(d2, r);
    if (A >= 0 && B >= 0) return A + B > 0;
    if (A <= 0 && B <= 0) return false;
    __int128 lhs = (__int128)A * A * dot(d2, d2);
    __int128 rhs = (__int128)B * B * dot(d1, d1);
    if (A > 0) return lhs > rhs;
    return rhs > lhs;
}

bool genuineBend(int p, int c, int w) {
    Pt d1 = P[p] - P[c];
    Pt d2 = P[w] - P[c];
    int64 cr = cross(d1, d2);
    if (cr == 0) return false;
    Pt r1 = P[(c - 1 + n) % n] - P[c];
    Pt r2 = P[(c + 1) % n] - P[c];
    auto strictBetween = [&](const Pt& r) {
        return cross(d1, r) * cr > 0 && cross(r, d2) * cr > 0;
    };
    bool liftBlocked = strictBetween(r1) || strictBetween(r2);
    if (!liftBlocked) {
        if (cross(d1, r1) == 0 && dot(d1, r1) > 0 && cross(r1, d2) * cross(r1, r2) > 0) liftBlocked = true;
        if (cross(d1, r2) == 0 && dot(d1, r2) > 0 && cross(r2, d2) * cross(r2, r1) > 0) liftBlocked = true;
        if (cross(d2, r1) == 0 && dot(d2, r1) > 0 && cross(r1, d1) * cross(r1, r2) > 0) liftBlocked = true;
        if (cross(d2, r2) == 0 && dot(d2, r2) > 0 && cross(r2, d1) * cross(r2, r1) > 0) liftBlocked = true;
    }
    if (!liftBlocked) return false;
    Pt n1 = {-r1.y * orientSign, r1.x * orientSign};
    Pt n2 = {r2.y * orientSign, -r2.x * orientSign};
    bool slide1 = dot(d1, n1) >= 0 && dot(d2, n1) >= 0 && sumDotPositive(d1, d2, r1);
    bool slide2 = dot(d1, n2) >= 0 && dot(d2, n2) >= 0 && sumDotPositive(d1, d2, r2);
    return !slide1 && !slide2;
}

double distPt(const Pt& a, const Pt& b) {
    double dx = double(a.x - b.x), dy = double(a.y - b.y);
    return sqrt(dx * dx + dy * dy);
}

int A, B;
vector<int> posCCW;
vector<vector<char>> E;
vector<vector<double>> D;
unordered_map<int, double> memo;
const double NEG = -1e100;

bool arcContains(int x, int y, int z) {
    int dxy = (posCCW[y] - posCCW[x] + n) % n;
    int dxz = (posCCW[z] - posCCW[x] + n) % n;
    return dxz <= dxy;
}

double solveG(int F, int p, int c) {
    int key = (F * n + p) * n + c;
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;
    int dir = arcContains(c, F, B) ? 1 : -1;
    auto rel = [&](int x) {
        return dir > 0 ? (posCCW[x] - posCCW[c] + n) % n : (posCCW[c] - posCCW[x] + n) % n;
    };
    int relF = rel(F);
    int relB = rel(B);
    double best = NEG;
    for (int w = 0; w < n; w++) {
        if (w == c || w == F || w == p) continue;
        if (!E[c][w] || !genuineBend(p, c, w)) continue;
        int rw = rel(w);
        if (rw > relF) continue;
        double val;
        if (w == B) {
            val = D[c][B];
        } else {
            int Fnew = (rw > relB) ? c : F;
            double rest = solveG(Fnew, c, w);
            if (rest <= NEG / 2) continue;
            val = D[c][w] + rest;
        }
        best = max(best, val);
    }
    memo[key] = best;
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a, b;
    if (!(cin >> n >> a >> b)) return 0;
    P.resize(n);
    for (int i = 0; i < n; i++) cin >> P[i].x >> P[i].y;
    int64 area2 = 0;
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        area2 += P[i].x * P[j].y - P[j].x * P[i].y;
    }
    orientSign = (area2 > 0) ? 1 : -1;
    vector<int> ccw(n);
    if (orientSign > 0) {
        iota(ccw.begin(), ccw.end(), 0);
    } else {
        for (int k = 0; k < n; k++) ccw[k] = (n - k) % n;
    }
    posCCW.assign(n, 0);
    for (int k = 0; k < n; k++) posCCW[ccw[k]] = k;
    A = a - 1;
    B = b - 1;
    E.assign(n, vector<char>(n, 0));
    D.assign(n, vector<double>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j) {
                E[i][j] = segmentExterior(i, j) ? 1 : 0;
                D[i][j] = distPt(P[i], P[j]);
            }
    double ans = NEG;
    if (E[A][B]) ans = max(ans, D[A][B]);
    for (int v = 0; v < n; v++) {
        if (v == A || v == B || !E[A][v]) continue;
        double rest = solveG(A, A, v);
        if (rest > NEG / 2) ans = max(ans, D[A][v] + rest);
    }
    cout << setprecision(10) << fixed << ans << "\n";
    return 0;
}
