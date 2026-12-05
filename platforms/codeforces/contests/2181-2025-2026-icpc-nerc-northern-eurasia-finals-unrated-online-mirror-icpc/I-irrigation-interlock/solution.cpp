#include <bits/stdc++.h>
using namespace std;

struct Pt {
    long long x, y;
    int id;
};

Pt operator-(const Pt& a, const Pt& b) {
    return {a.x - b.x, a.y - b.y, -1};
}

__int128 crossv(const Pt& a, const Pt& b) {
    return (__int128)a.x * b.y - (__int128)a.y * b.x;
}

__int128 dotv(const Pt& a, const Pt& b) {
    return (__int128)a.x * b.x + (__int128)a.y * b.y;
}

__int128 cross3(const Pt& a, const Pt& b, const Pt& c) {
    return crossv(b - a, c - a);
}

int sgn(__int128 v) {
    return (v > 0) - (v < 0);
}

bool operator<(const Pt& a, const Pt& b) {
    if (a.x != b.x) return a.x < b.x;
    if (a.y != b.y) return a.y < b.y;
    return a.id < b.id;
}

bool samePoint(const Pt& a, const Pt& b) {
    return a.x == b.x && a.y == b.y;
}

bool onSeg(const Pt& a, const Pt& b, const Pt& p) {
    return cross3(a, b, p) == 0 &&
           min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

bool segInter(const Pt& a, const Pt& b, const Pt& c, const Pt& d) {
    int o1 = sgn(cross3(a, b, c));
    int o2 = sgn(cross3(a, b, d));
    int o3 = sgn(cross3(c, d, a));
    int o4 = sgn(cross3(c, d, b));

    if (o1 * o2 < 0 && o3 * o4 < 0) return true;
    if (o1 == 0 && onSeg(a, b, c)) return true;
    if (o2 == 0 && onSeg(a, b, d)) return true;
    if (o3 == 0 && onSeg(c, d, a)) return true;
    if (o4 == 0 && onSeg(c, d, b)) return true;

    return false;
}

vector<Pt> convexHull(vector<Pt> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end(), samePoint), p.end());

    if (p.size() <= 1) return p;

    vector<Pt> lo, up;

    for (Pt q : p) {
        while (lo.size() >= 2 && cross3(lo[lo.size() - 2], lo.back(), q) <= 0) {
            lo.pop_back();
        }
        lo.push_back(q);
    }

    for (int i = (int)p.size() - 1; i >= 0; --i) {
        Pt q = p[i];

        while (up.size() >= 2 && cross3(up[up.size() - 2], up.back(), q) <= 0) {
            up.pop_back();
        }

        up.push_back(q);
    }

    lo.pop_back();
    up.pop_back();

    lo.insert(lo.end(), up.begin(), up.end());
    return lo;
}

// -1 outside, 0 boundary, 1 strictly inside
int pointInConvex(const vector<Pt>& h, const Pt& p) {
    int n = h.size();

    if (n == 1) {
        return samePoint(h[0], p) ? 0 : -1;
    }

    if (n == 2) {
        return onSeg(h[0], h[1], p) ? 0 : -1;
    }

    __int128 c1 = cross3(h[0], h[1], p);
    __int128 c2 = cross3(h[0], h[n - 1], p);

    if (c1 < 0 || c2 > 0) return -1;
    if (c1 == 0) return onSeg(h[0], h[1], p) ? 0 : -1;
    if (c2 == 0) return onSeg(h[0], h[n - 1], p) ? 0 : -1;

    int l = 1, r = n - 1;

    while (r - l > 1) {
        int mid = (l + r) / 2;

        if (cross3(h[0], h[mid], p) >= 0) {
            l = mid;
        } else {
            r = mid;
        }
    }

    __int128 c = cross3(h[l], h[l + 1], p);

    if (c < 0) return -1;
    if (c == 0) return 0;
    return 1;
}

int findEdgeContaining(const vector<Pt>& h, const Pt& p) {
    int n = h.size();

    for (int i = 0; i < n; i++) {
        if (onSeg(h[i], h[(i + 1) % n], p)) return i;
    }

    return -1;
}

int findIntersectEdge(const vector<Pt>& h, const Pt& a, const Pt& b) {
    int n = h.size();

    for (int i = 0; i < n; i++) {
        if (segInter(a, b, h[i], h[(i + 1) % n])) return i;
    }

    return -1;
}

struct BasicRes {
    bool found = false;
    int x1 = -1, x2 = -1, y1 = -1, y2 = -1;
    int status = 0; // 1 all inside, 2 all outside
};

BasicRes tryBasic(const vector<Pt>& X, const vector<Pt>& H) {
    BasicRes res;

    int inside = -1;
    int outside = -1;

    for (int i = 0; i < (int)X.size(); i++) {
        int st = pointInConvex(H, X[i]);

        if (st == 0) {
            int e = findEdgeContaining(H, X[i]);
            int other = (i == 0 ? 1 : 0);

            if (e != -1) {
                res.found = true;
                res.x1 = X[i].id;
                res.x2 = X[other].id;
                res.y1 = H[e].id;
                res.y2 = H[(e + 1) % H.size()].id;
                return res;
            }
        }

        if (st == 1) {
            if (inside == -1) inside = i;
        } else {
            if (outside == -1) outside = i;
        }
    }

    if (inside != -1 && outside != -1) {
        int e = findIntersectEdge(H, X[inside], X[outside]);

        if (e != -1) {
            res.found = true;
            res.x1 = X[inside].id;
            res.x2 = X[outside].id;
            res.y1 = H[e].id;
            res.y2 = H[(e + 1) % H.size()].id;
            return res;
        }
    }

    res.status = (outside == -1 ? 1 : 2);
    return res;
}

struct VecEvent {
    long long x, y;
    int pid;
    int type; // 0 start, 1 finish
};

int halfLL(long long x, long long y) {
    return (y > 0 || (y == 0 && x >= 0)) ? 0 : 1;
}

bool angleLessVec(const VecEvent& a, const VecEvent& b) {
    int ha = halfLL(a.x, a.y);
    int hb = halfLL(b.x, b.y);

    if (ha != hb) return ha < hb;

    __int128 cr = (__int128)a.x * b.y - (__int128)a.y * b.x;

    if (cr != 0) return cr > 0;

    if (a.x != b.x) return a.x < b.x;
    if (a.y != b.y) return a.y < b.y;
    if (a.pid != b.pid) return a.pid < b.pid;
    return a.type < b.type;
}

bool sameDir(const VecEvent& a, const VecEvent& b) {
    return halfLL(a.x, a.y) == halfLL(b.x, b.y) &&
           ((__int128)a.x * b.y - (__int128)a.y * b.x) == 0;
}

bool above(const Pt& p, const Pt& vi, const Pt& vj) {
    return cross3(p, vi, vj) > 0;
}

bool below(const Pt& p, const Pt& vi, const Pt& vj) {
    return cross3(p, vi, vj) < 0;
}

bool belowEq(const Pt& p, const Pt& vi, const Pt& vj) {
    return cross3(p, vi, vj) <= 0;
}

// Returns one tangent endpoint. For our addArc convention,
// Ltangent_PointPolyC is used as right tangent.
int Ltangent_PointPolyC(const Pt& P, const vector<Pt>& V) {
    int n = (int)V.size();

    auto at = [&](int i) -> const Pt& {
        i %= n;
        if (i < 0) i += n;
        return V[i];
    };

    if (above(P, V[n - 1], V[0]) && !below(P, V[1], V[0])) {
        return 0;
    }

    int a = 0, b = n;

    while (true) {
        if (b - a == 1) {
            if (below(P, at(a), at(b))) return a % n;
            return b % n;
        }

        int c = (a + b) / 2;

        bool dnC = below(P, at(c + 1), at(c));

        if (above(P, at(c - 1), at(c)) && !dnC) {
            return c % n;
        }

        bool dnA = below(P, at(a + 1), at(a));

        if (dnA) {
            if (!dnC) {
                b = c;
            } else {
                if (below(P, at(a), at(c))) b = c;
                else a = c;
            }
        } else {
            if (dnC) {
                a = c;
            } else {
                if (above(P, at(a), at(c))) b = c;
                else a = c;
            }
        }
    }
}

// Returns one tangent endpoint. For our addArc convention,
// Rtangent_PointPolyC is used as left tangent.
// Important: uses belowEq to handle collinear tangent-edge cases.
int Rtangent_PointPolyC(const Pt& P, const vector<Pt>& V) {
    int n = (int)V.size();

    auto at = [&](int i) -> const Pt& {
        i %= n;
        if (i < 0) i += n;
        return V[i];
    };

    if (belowEq(P, V[1], V[0]) && !above(P, V[n - 1], V[0])) {
        return 0;
    }

    int a = 0, b = n;

    while (true) {
        if (b - a == 1) {
            if (above(P, at(a), at(b))) return a % n;
            return b % n;
        }

        int c = (a + b) / 2;

        bool dnC = belowEq(P, at(c + 1), at(c));

        if (dnC && !above(P, at(c - 1), at(c))) {
            return c % n;
        }

        bool upA = above(P, at(a + 1), at(a));

        if (upA) {
            if (dnC) {
                b = c;
            } else {
                if (above(P, at(a), at(c))) b = c;
                else a = c;
            }
        } else {
            if (!dnC) {
                a = c;
            } else {
                if (belowEq(P, at(a), at(c))) b = c;
                else a = c;
            }
        }
    }
}

const int INF = 1e9;

struct Best2 {
    pair<int, int> a, b; // {right endpoint, id}
};

Best2 mergeBest(Best2 x, Best2 y) {
    vector<pair<int, int>> v = {x.a, x.b, y.a, y.b};
    sort(v.begin(), v.end());

    Best2 res{{INF, -1}, {INF, -1}};

    for (auto p : v) {
        if (p.second == -1) continue;

        if (res.a.second == -1) {
            res.a = p;
        } else if (p.second != res.a.second) {
            res.b = p;
            break;
        }
    }

    return res;
}

struct SegTree {
    int n;
    vector<Best2> st;

    SegTree(const vector<pair<int, int>>& arr) {
        int m = arr.size();

        n = 1;
        while (n < m) n <<= 1;

        st.assign(2 * n, {{INF, -1}, {INF, -1}});

        for (int i = 0; i < m; i++) {
            st[n + i] = {arr[i], {INF, -1}};
        }

        for (int i = n - 1; i >= 1; i--) {
            st[i] = mergeBest(st[i << 1], st[i << 1 | 1]);
        }
    }

    Best2 query(int l, int r) const {
        if (l > r) return {{INF, -1}, {INF, -1}};

        l += n;
        r += n;

        Best2 res{{INF, -1}, {INF, -1}};

        while (l <= r) {
            if (l & 1) res = mergeBest(res, st[l++]);
            if (!(r & 1)) res = mergeBest(res, st[r--]);

            l >>= 1;
            r >>= 1;
        }

        return res;
    }
};

struct HardRes {
    bool found = false;
    int x1 = -1, x2 = -1, y1 = -1, y2 = -1;
};

HardRes hardOutside(const vector<Pt>& X, const vector<Pt>& H) {
    int n = X.size();

    vector<VecEvent> vecs;
    vecs.reserve(2 * n);

    auto addArc = [&](int i, const Pt& right, const Pt& left) {
        vecs.push_back({right.x - X[i].x, right.y - X[i].y, i, 0});
        vecs.push_back({X[i].x - left.x, X[i].y - left.y, i, 1});
    };

    if (H.size() == 2) {
        Pt a = H[0];
        Pt b = H[1];
        Pt ab = b - a;

        for (int i = 0; i < n; i++) {
            __int128 cr = cross3(a, b, X[i]);

            Pt right, left;

            if (cr > 0) {
                right = b;
                left = a;
            } else if (cr < 0) {
                right = a;
                left = b;
            } else {
                __int128 dp = dotv(X[i] - a, ab);

                if (dp < 0) {
                    right = a;
                    left = b;
                } else {
                    right = b;
                    left = a;
                }
            }

            addArc(i, right, left);
        }
    } else {
        for (int i = 0; i < n; i++) {
            int rt = Ltangent_PointPolyC(X[i], H);
            int lt = Rtangent_PointPolyC(X[i], H);

            addArc(i, H[rt], H[lt]);
        }
    }

    sort(vecs.begin(), vecs.end(), angleLessVec);

    vector<int> L(n), R(n);

    int gid = -1;

    for (int i = 0; i < (int)vecs.size(); i++) {
        if (i == 0 || !sameDir(vecs[i], vecs[i - 1])) gid++;

        if (vecs[i].type == 0) {
            L[vecs[i].pid] = gid;
        } else {
            R[vecs[i].pid] = gid;
        }
    }

    int K = gid + 1;

    struct Interval {
        int l, r, id;
    };

    vector<Interval> intervals(n);

    for (int i = 0; i < n; i++) {
        int l = L[i];
        int r = R[i];

        if (r < l) r += K;

        intervals[i] = {l, r, i};
    }

    struct Copy {
        int l, r, id;
    };

    vector<Copy> copies;
    copies.reserve(2 * n);

    for (auto in : intervals) {
        copies.push_back({in.l, in.r, in.id});
        copies.push_back({in.l + K, in.r + K, in.id});
    }

    sort(copies.begin(), copies.end(), [](const Copy& a, const Copy& b) {
        if (a.l != b.l) return a.l < b.l;
        return a.r < b.r;
    });

    vector<int> starts(copies.size());
    vector<pair<int, int>> arr(copies.size());

    for (int i = 0; i < (int)copies.size(); i++) {
        starts[i] = copies[i].l;
        arr[i] = {copies[i].r, copies[i].id};
    }

    SegTree st(arr);

    for (auto in : intervals) {
        int ql = lower_bound(starts.begin(), starts.end(), in.r) - starts.begin();
        int qr = upper_bound(starts.begin(), starts.end(), in.l + K) - starts.begin() - 1;

        if (ql > qr) continue;

        Best2 got = st.query(ql, qr);
        pair<int, int> cand[2] = {got.a, got.b};

        for (auto [val, j] : cand) {
            if (j == -1 || j == in.id || val > in.l + K) continue;

            int e = findIntersectEdge(H, X[in.id], X[j]);

            if (e != -1) {
                return {
                    true,
                    X[in.id].id,
                    X[j].id,
                    H[e].id,
                    H[(e + 1) % H.size()].id
                };
            }
        }
    }

    return {};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<Pt> A(n);

        for (int i = 0; i < n; i++) {
            cin >> A[i].x >> A[i].y;
            A[i].id = i + 1;
        }

        int m;
        cin >> m;

        vector<Pt> B(m);

        for (int i = 0; i < m; i++) {
            cin >> B[i].x >> B[i].y;
            B[i].id = i + 1;
        }

        vector<Pt> hA = convexHull(A);
        vector<Pt> hB = convexHull(B);

        BasicRes ra = tryBasic(A, hB);

        if (ra.found) {
            cout << ra.x1 << ' ' << ra.x2 << ' ' << ra.y1 << ' ' << ra.y2 << '\n';
            continue;
        }

        BasicRes rb = tryBasic(B, hA);

        if (rb.found) {
            cout << rb.y1 << ' ' << rb.y2 << ' ' << rb.x1 << ' ' << rb.x2 << '\n';
            continue;
        }

        bool done = false;

        if (ra.status == 2) {
            HardRes hr = hardOutside(A, hB);

            if (hr.found) {
                cout << hr.x1 << ' ' << hr.x2 << ' ' << hr.y1 << ' ' << hr.y2 << '\n';
                done = true;
            }
        }

        if (!done && rb.status == 2) {
            HardRes hr = hardOutside(B, hA);

            if (hr.found) {
                cout << hr.y1 << ' ' << hr.y2 << ' ' << hr.x1 << ' ' << hr.x2 << '\n';
                done = true;
            }
        }

        if (!done) {
            cout << -1 << '\n';
        }
    }

    return 0;
}