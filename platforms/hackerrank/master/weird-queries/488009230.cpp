#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    int m;
    if (!(cin >> n >> m)) {
        return 0;
    }
    vector<vector<int>> arr(2, vector<int>(n));
    for (int id = 0; id < 2; id++) {
        for (int i = 0; i < n; i++) {
            cin >> arr[id][i];
        }
    }
    struct Treap {
        vector<int> val;
        vector<int> pr;
        vector<int> l;
        vector<int> r;
        vector<int> sz;
        vector<int> rev;
        unsigned int rng;
        Treap() {
            rng = 123456789u;
            val.push_back(0);
            pr.push_back(0);
            l.push_back(0);
            r.push_back(0);
            sz.push_back(0);
            rev.push_back(0);
        }
        int newNode(int v) {
            rng = rng * 1664525u + 1013904223u;
            val.push_back(v);
            pr.push_back((int)(rng >> 1));
            l.push_back(0);
            r.push_back(0);
            sz.push_back(1);
            rev.push_back(0);
            return (int)val.size() - 1;
        }
        int getSize(int t) {
            return t ? sz[t] : 0;
        }
        void upd(int t) {
            if (t) {
                sz[t] = 1 + getSize(l[t]) + getSize(r[t]);
            }
        }
        void push(int t) {
            if (t && rev[t]) {
                rev[t] = 0;
                int tmp = l[t];
                l[t] = r[t];
                r[t] = tmp;
                if (l[t]) {
                    rev[l[t]] ^= 1;
                }
                if (r[t]) {
                    rev[r[t]] ^= 1;
                }
            }
        }
        void split(int t, int k, int &left, int &right) {
            if (!t) {
                left = 0;
                right = 0;
                return;
            }
            push(t);
            if (getSize(l[t]) >= k) {
                split(l[t], k, left, l[t]);
                right = t;
                upd(right);
            } else {
                split(r[t], k - getSize(l[t]) - 1, r[t], right);
                left = t;
                upd(left);
            }
        }
        int merge(int a, int b) {
            if (!a) {
                return b;
            }
            if (!b) {
                return a;
            }
            if (pr[a] < pr[b]) {
                push(a);
                r[a] = merge(r[a], b);
                upd(a);
                return a;
            } else {
                push(b);
                l[b] = merge(a, l[b]);
                upd(b);
                return b;
            }
        }
        void collect(int t, vector<int> &out) {
            if (!t) {
                return;
            }
            push(t);
            collect(l[t], out);
            out.push_back(val[t]);
            collect(r[t], out);
        }
    };
    Treap treap;
    int roots[2];
    roots[0] = 0;
    roots[1] = 0;
    for (int id = 0; id < 2; id++) {
        int root = 0;
        for (int i = 0; i < n; i++) {
            int node = treap.newNode(arr[id][i]);
            root = treap.merge(root, node);
        }
        roots[id] = root;
    }
    struct Point {
        double x;
        double y;
    };
    struct Circle {
        double cx;
        double cy;
        double r;
        bool valid;
    };
    auto distPt = [&](Point a, Point b) {
        double dx = a.x - b.x;
        double dy = a.y - b.y;
        return sqrt(dx * dx + dy * dy);
    };
    auto circleContains = [&](Circle c, Point p) {
        double dx = p.x - c.cx;
        double dy = p.y - c.cy;
        return sqrt(dx * dx + dy * dy) <= c.r + 1e-9;
    };
    auto makeDiameter = [&](Point a, Point b) {
        Circle c;
        c.cx = (a.x + b.x) / 2.0;
        c.cy = (a.y + b.y) / 2.0;
        c.r = distPt(a, b) / 2.0;
        c.valid = true;
        return c;
    };
    auto makeCircumcircle = [&](Point a, Point b, Point cc) {
        Circle c;
        c.cx = 0;
        c.cy = 0;
        c.r = -1;
        c.valid = false;
        double d = 2.0 * (a.x * (b.y - cc.y) + b.x * (cc.y - a.y) + cc.x * (a.y - b.y));
        if (fabs(d) < 1e-12) {
            return c;
        }
        double a2 = a.x * a.x + a.y * a.y;
        double b2 = b.x * b.x + b.y * b.y;
        double c2 = cc.x * cc.x + cc.y * cc.y;
        c.cx = (a2 * (b.y - cc.y) + b2 * (cc.y - a.y) + c2 * (a.y - b.y)) / d;
        c.cy = (a2 * (cc.x - b.x) + b2 * (a.x - cc.x) + c2 * (b.x - a.x)) / d;
        Point center;
        center.x = c.cx;
        center.y = c.cy;
        c.r = distPt(center, a);
        c.valid = true;
        return c;
    };
    auto makeCircleTwoPoints = [&](vector<Point> &pts, int i, int j) {
        Circle circ = makeDiameter(pts[i], pts[j]);
        Circle left;
        left.cx = 0;
        left.cy = 0;
        left.r = -1;
        left.valid = false;
        Circle right;
        right.cx = 0;
        right.cy = 0;
        right.r = -1;
        right.valid = false;
        double pqx = pts[j].x - pts[i].x;
        double pqy = pts[j].y - pts[i].y;
        for (int k = 0; k < j; k++) {
            Point p = pts[k];
            if (circleContains(circ, p)) {
                continue;
            }
            double cross = pqx * (p.y - pts[i].y) - pqy * (p.x - pts[i].x);
            Circle c = makeCircumcircle(pts[i], pts[j], p);
            if (!c.valid) {
                continue;
            }
            double crossCenter = pqx * (c.cy - pts[i].y) - pqy * (c.cx - pts[i].x);
            if (cross > 0) {
                if (!left.valid) {
                    left = c;
                } else {
                    double leftCross = pqx * (left.cy - pts[i].y) - pqy * (left.cx - pts[i].x);
                    if (crossCenter > leftCross) {
                        left = c;
                    }
                }
            } else if (cross < 0) {
                if (!right.valid) {
                    right = c;
                } else {
                    double rightCross = pqx * (right.cy - pts[i].y) - pqy * (right.cx - pts[i].x);
                    if (crossCenter < rightCross) {
                        right = c;
                    }
                }
            }
        }
        if (!left.valid && !right.valid) {
            return circ;
        }
        if (!left.valid) {
            return right;
        }
        if (!right.valid) {
            return left;
        }
        return (left.r <= right.r) ? left : right;
    };
    auto makeCircleOnePoint = [&](vector<Point> &pts, int i) {
        Circle circ;
        circ.cx = pts[i].x;
        circ.cy = pts[i].y;
        circ.r = 0;
        circ.valid = true;
        for (int j = 0; j < i; j++) {
            if (circleContains(circ, pts[j])) {
                continue;
            }
            if (circ.r == 0) {
                circ = makeDiameter(pts[i], pts[j]);
            } else {
                circ = makeCircleTwoPoints(pts, i, j);
            }
        }
        return circ;
    };
    unsigned int shuffleRng = 987654321u;
    auto smallestEnclosingCircle = [&](vector<Point> pts) {
        int sz = (int)pts.size();
        for (int i = sz - 1; i > 0; i--) {
            shuffleRng = shuffleRng * 1664525u + 1013904223u;
            int j = (int)(shuffleRng % (unsigned int)(i + 1));
            Point tmp = pts[i];
            pts[i] = pts[j];
            pts[j] = tmp;
        }
        Circle circ;
        circ.cx = 0;
        circ.cy = 0;
        circ.r = -1;
        circ.valid = false;
        for (int i = 0; i < sz; i++) {
            if (!circ.valid || !circleContains(circ, pts[i])) {
                circ = makeCircleOnePoint(pts, i);
            }
        }
        return circ.r;
    };
    cout << fixed;
    cout.precision(2);
    for (int qi = 0; qi < m; qi++) {
        int type;
        cin >> type;
        if (type == 1) {
            int id;
            int l;
            int r;
            cin >> id >> l >> r;
            l--;
            r--;
            int a;
            int bc;
            treap.split(roots[id], l, a, bc);
            int b;
            int c;
            treap.split(bc, r - l + 1, b, c);
            if (b) {
                treap.rev[b] ^= 1;
            }
            roots[id] = treap.merge(a, treap.merge(b, c));
        } else if (type == 2) {
            int id;
            int l1;
            int r1;
            int l2;
            int r2;
            cin >> id >> l1 >> r1 >> l2 >> r2;
            l1--;
            r1--;
            l2--;
            r2--;
            int la = r1 - l1 + 1;
            int lm = l2 - r1 - 1;
            int lb = r2 - l2 + 1;
            int a;
            int bc;
            treap.split(roots[id], l1, a, bc);
            int A;
            int rest;
            treap.split(bc, la, A, rest);
            int Mmid;
            int rest2;
            treap.split(rest, lm, Mmid, rest2);
            int B;
            int c;
            treap.split(rest2, lb, B, c);
            roots[id] = treap.merge(a, treap.merge(B, treap.merge(Mmid, treap.merge(A, c))));
        } else if (type == 3) {
            int l;
            int r;
            cin >> l >> r;
            l--;
            r--;
            int len = r - l + 1;
            int a0;
            int bc0;
            treap.split(roots[0], l, a0, bc0);
            int b0;
            int c0;
            treap.split(bc0, len, b0, c0);
            int a1;
            int bc1;
            treap.split(roots[1], l, a1, bc1);
            int b1;
            int c1;
            treap.split(bc1, len, b1, c1);
            roots[0] = treap.merge(a0, treap.merge(b1, c0));
            roots[1] = treap.merge(a1, treap.merge(b0, c1));
        } else if (type == 4) {
            int l;
            int r;
            cin >> l >> r;
            l--;
            r--;
            int len = r - l + 1;
            int a0;
            int bc0;
            treap.split(roots[0], l, a0, bc0);
            int b0;
            int c0;
            treap.split(bc0, len, b0, c0);
            int a1;
            int bc1;
            treap.split(roots[1], l, a1, bc1);
            int b1;
            int c1;
            treap.split(bc1, len, b1, c1);
            vector<int> xs;
            vector<int> ys;
            xs.reserve(len);
            ys.reserve(len);
            treap.collect(b0, xs);
            treap.collect(b1, ys);
            roots[0] = treap.merge(a0, treap.merge(b0, c0));
            roots[1] = treap.merge(a1, treap.merge(b1, c1));
            vector<Point> pts;
            pts.reserve(len);
            for (int i = 0; i < len; i++) {
                Point p;
                p.x = xs[i];
                p.y = ys[i];
                pts.push_back(p);
            }
            double ans = smallestEnclosingCircle(pts);
            cout << ans << endl;
        }
    }    return 0;
}
