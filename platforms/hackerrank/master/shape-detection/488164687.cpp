#include <bits/stdc++.h>
using namespace std;

struct Pt {
    int x, y;
    bool operator<(Pt const& o) const {
        return x != o.x ? x < o.x : y < o.y;
    }
    bool operator==(Pt const& o) const { return x == o.x && y == o.y; }
};

static long long cross(const Pt& o, const Pt& a, const Pt& b) {
    return 1LL * (a.x - o.x) * (b.y - o.y) - 1LL * (a.y - o.y) * (b.x - o.x);
}

static vector<Pt> convexHull(vector<Pt> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 1) return pts;
    vector<Pt> lower, upper;
    for (auto& p : pts) {
        while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower.back(), p) <= 0)
            lower.pop_back();
        lower.push_back(p);
    }
    for (int i = (int)pts.size() - 1; i >= 0; i--) {
        Pt p = pts[i];
        while (upper.size() >= 2 && cross(upper[upper.size() - 2], upper.back(), p) <= 0)
            upper.pop_back();
        upper.push_back(p);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

static double perpDist(const Pt& p, const Pt& a, const Pt& b) {
    double dx = b.x - a.x, dy = b.y - a.y;
    double L = hypot(dx, dy);
    if (L == 0) return hypot(p.x - a.x, p.y - a.y);
    return fabs(dy * p.x - dx * p.y + (double)b.x * a.y - (double)b.y * a.x) / L;
}

static vector<Pt> dpChain(const vector<Pt>& chain, double eps) {
    if (chain.size() <= 2) return chain;
    Pt a = chain.front(), b = chain.back();
    double dmax = -1;
    int idx = -1;
    for (int i = 1; i + 1 < (int)chain.size(); i++) {
        double d = perpDist(chain[i], a, b);
        if (d > dmax) {
            dmax = d;
            idx = i;
        }
    }
    if (dmax > eps) {
        vector<Pt> left(chain.begin(), chain.begin() + idx + 1);
        vector<Pt> right(chain.begin() + idx, chain.end());
        vector<Pt> l = dpChain(left, eps);
        vector<Pt> r = dpChain(right, eps);
        l.pop_back();
        l.insert(l.end(), r.begin(), r.end());
        return l;
    }
    return {a, b};
}

static int approxVertices(const vector<Pt>& h, double eps) {
    if (h.size() < 3) return (int)h.size();
    int far = 0;
    double bd = -1;
    for (int i = 0; i < (int)h.size(); i++) {
        double d = hypot(h[i].x - h[0].x, h[i].y - h[0].y);
        if (d > bd) {
            bd = d;
            far = i;
        }
    }
    vector<Pt> c1(h.begin(), h.begin() + far + 1);
    vector<Pt> c2(h.begin() + far, h.end());
    c2.push_back(h[0]);
    vector<Pt> r1 = dpChain(c1, eps);
    vector<Pt> r2 = dpChain(c2, eps);
    return (int)r1.size() - 1 + (int)r2.size() - 1;
}

struct Comp {
    vector<int> px;
    int sides = 0;
};

static vector<Comp> components(const vector<char>& mask, int R, int C) {
    vector<char> seen(R * C, 0);
    vector<Comp> comps;
    vector<int> stack;
    const int dr[4] = {1, -1, 0, 0};
    const int dc[4] = {0, 0, 1, -1};
    for (int i = 0; i < R * C; i++) {
        if (!mask[i] || seen[i]) continue;
        Comp comp;
        stack.clear();
        stack.push_back(i);
        seen[i] = 1;
        while (!stack.empty()) {
            int cur = stack.back();
            stack.pop_back();
            comp.px.push_back(cur);
            int r = cur / C, c = cur % C;
            if (r == 0) comp.sides |= 1;
            if (r == R - 1) comp.sides |= 2;
            if (c == 0) comp.sides |= 4;
            if (c == C - 1) comp.sides |= 8;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                int ni = nr * C + nc;
                if (mask[ni] && !seen[ni]) {
                    seen[ni] = 1;
                    stack.push_back(ni);
                }
            }
        }
        comps.push_back(std::move(comp));
    }
    return comps;
}

static void fillHoles(vector<char>& mask, int R, int C) {
    vector<char> reach(R * C, 0);
    vector<int> stack;
    auto seed = [&](int idx) {
        if (!mask[idx] && !reach[idx]) {
            reach[idx] = 1;
            stack.push_back(idx);
        }
    };
    for (int c = 0; c < C; c++) {
        seed(c);
        seed((R - 1) * C + c);
    }
    for (int r = 0; r < R; r++) {
        seed(r * C);
        seed(r * C + C - 1);
    }
    const int dr[4] = {1, -1, 0, 0};
    const int dc[4] = {0, 0, 1, -1};
    while (!stack.empty()) {
        int cur = stack.back();
        stack.pop_back();
        int r = cur / C, c = cur % C;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int ni = nr * C + nc;
            if (!mask[ni] && !reach[ni]) {
                reach[ni] = 1;
                stack.push_back(ni);
            }
        }
    }
    for (int i = 0; i < R * C; i++)
        if (!reach[i]) mask[i] = 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<array<int, 3>> pix;
    vector<int> rowLen;
    string line;
    while (std::getline(cin, line)) {
        if (line.find(',') == string::npos) continue;
        stringstream ss(line);
        string tok;
        int cnt = 0;
        while (ss >> tok) {
            int b, g, r;
            char c1, c2;
            stringstream ts(tok);
            ts >> b >> c1 >> g >> c2 >> r;
            pix.push_back({r, g, b});
            cnt++;
        }
        if (cnt > 0) rowLen.push_back(cnt);
    }
    int R = (int)rowLen.size();
    if (R == 0) return 0;
    int C = rowLen[0];
    vector<int> cr, cg, cb;
    auto addPatch = [&](int r0, int c0) {
        for (int r = r0; r < min(R, r0 + 5); r++)
            for (int c = c0; c < min(C, c0 + 5); c++) {
                auto& p = pix[r * C + c];
                cr.push_back(p[0]);
                cg.push_back(p[1]);
                cb.push_back(p[2]);
            }
    };
    addPatch(0, 0);
    addPatch(0, max(0, C - 5));
    addPatch(max(0, R - 5), 0);
    addPatch(max(0, R - 5), max(0, C - 5));
    auto median = [](vector<int> v) {
        nth_element(v.begin(), v.begin() + v.size() / 2, v.end());
        return (double)v[v.size() / 2];
    };
    double br = median(cr), bg = median(cg), bb = median(cb);
    vector<double> dist(R * C);
    for (int i = 0; i < R * C; i++) {
        double dr = pix[i][0] - br, dg = pix[i][1] - bg, db = pix[i][2] - bb;
        dist[i] = sqrt(dr * dr + dg * dg + db * db);
    }
    // minimax (watershed) cost from border over adjacent-pixel color steps
    auto step = [&](int i, int j) {
        double dr = pix[i][0] - pix[j][0], dg = pix[i][1] - pix[j][1], db = pix[i][2] - pix[j][2];
        return sqrt(dr * dr + dg * dg + db * db);
    };
    const double INF = 1e18;
    vector<double> cost(R * C, INF);
    using Node = tuple<double, int>;
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    auto seed = [&](int idx) {
        if (cost[idx] > 0) {
            cost[idx] = 0;
            pq.push({0.0, idx});
        }
    };
    for (int c = 0; c < C; c++) {
        seed(c);
        seed((R - 1) * C + c);
    }
    for (int r = 0; r < R; r++) {
        seed(r * C);
        seed(r * C + C - 1);
    }
    while (!pq.empty()) {
        auto [cst, cur] = pq.top();
        pq.pop();
        if (cst > cost[cur]) continue;
        int r = cur / C, c = cur % C;
        const int drs[4] = {1, -1, 0, 0};
        const int dcs[4] = {0, 0, 1, -1};
        for (int d = 0; d < 4; d++) {
            int nr = r + drs[d], nc = c + dcs[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int ni = nr * C + nc;
            double nc2 = max(cst, step(cur, ni));
            if (nc2 < cost[ni]) {
                cost[ni] = nc2;
                pq.push({nc2, ni});
            }
        }
    }
    vector<char> mask(R * C, 0);
    long long maskCnt = 0;
    for (int i = 0; i < R * C; i++) {
        bool isBg = cost[i] < 25.0 && dist[i] < 60.0;
        if (!isBg) {
            mask[i] = 1;
            maskCnt++;
        }
    }
    if (maskCnt < 0.001 * R * C || maskCnt > 0.999 * R * C) {
        maskCnt = 0;
        for (int i = 0; i < R * C; i++) {
            mask[i] = dist[i] > 35 ? 1 : 0;
            maskCnt += mask[i];
        }
    }
    vector<char> m(R * C, 1);
    if (maskCnt >= 0.001 * R * C) {
        fillHoles(mask, R, C);
        vector<Comp> comps = components(mask, R, C);
        sort(comps.begin(), comps.end(),
             [](const Comp& a, const Comp& b) { return a.px.size() > b.px.size(); });
        int pick = 0;
        if (!comps.empty() && comps[0].sides == 15 &&
            (double)comps[0].px.size() > 0.6 * R * C && comps.size() > 1)
            pick = 1;
        fill(m.begin(), m.end(), 0);
        if (!comps.empty())
            for (int idx : comps[pick].px) m[idx] = 1;
    }
    vector<Pt> pts;
    double sx = 0, sy = 0;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            if (m[r * C + c]) {
                pts.push_back({c, r});
                sx += c;
                sy += r;
            }
    double A = pts.size();
    if (A == 0) {
        cout << "box\n";
        return 0;
    }
    vector<Pt> h = convexHull(pts);
    double bestArea = 1e100;
    int n = h.size();
    double hullPerim = 0;
    for (int i = 0; i < n; i++) {
        Pt p1 = h[i], p2 = h[(i + 1) % n];
        hullPerim += hypot(p2.x - p1.x, p2.y - p1.y);
        double dx = p2.x - p1.x, dy = p2.y - p1.y;
        double L = hypot(dx, dy);
        if (L == 0) continue;
        double ux = dx / L, uy = dy / L;
        double vx = -uy, vy = ux;
        double umin = 1e100, umax = -1e100, vmin = 1e100, vmax = -1e100;
        for (auto& p : h) {
            double u = p.x * ux + p.y * uy;
            double v = p.x * vx + p.y * vy;
            umin = min(umin, u);
            umax = max(umax, u);
            vmin = min(vmin, v);
            vmax = max(vmax, v);
        }
        double area = (umax - umin + 1) * (vmax - vmin + 1);
        bestArea = min(bestArea, area);
    }
    double rectfill = bestArea > 0 ? A / bestArea : 0;
    int nvert = approxVertices(h, 0.012 * hullPerim);
    double cx = sx / A, cy = sy / A;
    double mu20 = 0, mu02 = 0, mu11 = 0;
    for (auto& p : pts) {
        double dx = p.x - cx, dy = p.y - cy;
        mu20 += dx * dx;
        mu02 += dy * dy;
        mu11 += dx * dy;
    }
    mu20 /= A;
    mu02 /= A;
    mu11 /= A;
    double tr = mu20 + mu02;
    double det = mu20 * mu02 - mu11 * mu11;
    double disc = sqrt(max(0.0, (tr / 2) * (tr / 2) - det));
    double l1 = tr / 2 + disc, l2 = tr / 2 - disc;
    double aspect = l2 > 0 ? sqrt(l1 / l2) : 1.0;
    // algebraic circle fit on non-border boundary points
    double fcx = cx, fcy = cy;
    {
        double Sxx = 0, Sxy = 0, Sx = 0, Syy = 0, Sy = 0, S1 = 0;
        double bx = 0, by = 0, b1 = 0;
        int cnt = 0;
        for (int r = 1; r < R - 1; r++)
            for (int c = 1; c < C - 1; c++) {
                if (!m[r * C + c]) continue;
                if (m[(r - 1) * C + c] && m[(r + 1) * C + c] && m[r * C + c - 1] && m[r * C + c + 1])
                    continue;
                double x = c, y = r;
                double rhs = -(x * x + y * y);
                Sxx += x * x; Sxy += x * y; Sx += x;
                Syy += y * y; Sy += y; S1 += 1;
                bx += x * rhs; by += y * rhs; b1 += rhs;
                cnt++;
            }
        if (cnt >= 20) {
            double M[3][4] = {{Sxx, Sxy, Sx, bx}, {Sxy, Syy, Sy, by}, {Sx, Sy, S1, b1}};
            for (int col = 0; col < 3; col++) {
                int piv = col;
                for (int r = col + 1; r < 3; r++)
                    if (fabs(M[r][col]) > fabs(M[piv][col])) piv = r;
                for (int k = 0; k < 4; k++) swap(M[col][k], M[piv][k]);
                if (fabs(M[col][col]) < 1e-12) continue;
                for (int r = 0; r < 3; r++) {
                    if (r == col) continue;
                    double f = M[r][col] / M[col][col];
                    for (int k = col; k < 4; k++) M[r][k] -= f * M[col][k];
                }
            }
            if (fabs(M[0][0]) > 1e-12 && fabs(M[1][1]) > 1e-12) {
                fcx = -(M[0][3] / M[0][0]) / 2;
                fcy = -(M[1][3] / M[1][1]) / 2;
            }
        }
    }
    // radial aspect from fitted center
    double raspect = -1;
    {
        vector<double> rs;
        const int ND = 144;
        double maxr = hypot(R, C) + 2;
        for (int k = 0; k < ND; k++) {
            double th = 2 * M_PI * k / ND;
            double dx = cos(th), dy = sin(th);
            double lastIn = -1;
            bool borderInside = false;
            for (double r = 0; r < maxr; r += 0.5) {
                int x = (int)lround(fcx + dx * r);
                int y = (int)lround(fcy + dy * r);
                if (x < 0 || x >= C || y < 0 || y >= R) {
                    borderInside = lastIn >= 0 && (r - lastIn) < 2.0;
                    break;
                }
                if (m[y * C + x]) lastIn = r;
                else if (lastIn >= 0) break;
            }
            if (lastIn > 3 && !borderInside) rs.push_back(lastIn);
        }
        if (rs.size() >= 20) {
            sort(rs.begin(), rs.end());
            int dec = max(1, (int)rs.size() / 10);
            double lo = 0, hi = 0;
            for (int i = 0; i < dec; i++) lo += rs[i];
            for (int i = 0; i < dec; i++) hi += rs[rs.size() - 1 - i];
            lo /= dec;
            hi /= dec;
            if (lo > 0) raspect = hi / lo;
        }
    }
    // robust circle-vs-ellipse boundary fit
    double fitAb = -1, circRms = 0, ellRms = 0;
    {
        vector<pair<double, double>> bp;
        for (int r = 1; r < R - 1; r++)
            for (int c = 1; c < C - 1; c++) {
                if (!m[r * C + c]) continue;
                if (m[(r - 1) * C + c] && m[(r + 1) * C + c] && m[r * C + c - 1] && m[r * C + c + 1])
                    continue;
                bp.push_back({c, r});
            }
        if (bp.size() >= 30) {
            int nb = bp.size();
            vector<double> w(nb, 1.0);
            double ccx = cx, ccy = cy, RR = 0;
            auto solve3 = [](double M[3][4], double out[3]) {
                for (int col = 0; col < 3; col++) {
                    int piv = col;
                    for (int r = col + 1; r < 3; r++)
                        if (fabs(M[r][col]) > fabs(M[piv][col])) piv = r;
                    for (int k = 0; k < 4; k++) swap(M[col][k], M[piv][k]);
                    if (fabs(M[col][col]) < 1e-12) continue;
                    for (int r = 0; r < 3; r++) {
                        if (r == col) continue;
                        double f = M[r][col] / M[col][col];
                        for (int k = col; k < 4; k++) M[r][k] -= f * M[col][k];
                    }
                }
                for (int i = 0; i < 3; i++)
                    out[i] = fabs(M[i][i]) > 1e-12 ? M[i][3] / M[i][i] : 0;
            };
            for (int it = 0; it < 6; it++) {
                double Sxx = 0, Sxy = 0, Sx = 0, Syy = 0, Sy = 0, S1 = 0;
                double bx = 0, by = 0, b1 = 0;
                for (int i = 0; i < nb; i++) {
                    double x = bp[i].first, y = bp[i].second;
                    double rhs = -(x * x + y * y);
                    double wi = w[i];
                    Sxx += wi * x * x; Sxy += wi * x * y; Sx += wi * x;
                    Syy += wi * y * y; Sy += wi * y; S1 += wi;
                    bx += wi * x * rhs; by += wi * y * rhs; b1 += wi * rhs;
                }
                double M[3][4] = {{Sxx, Sxy, Sx, bx}, {Sxy, Syy, Sy, by}, {Sx, Sy, S1, b1}};
                double sol[3];
                solve3(M, sol);
                ccx = -sol[0] / 2;
                ccy = -sol[1] / 2;
                RR = sqrt(max(0.0, (sol[0] * sol[0] + sol[1] * sol[1]) / 4 - sol[2]));
                for (int i = 0; i < nb; i++) {
                    double r = hypot(bp[i].first - ccx, bp[i].second - ccy);
                    double res = fabs(r - RR);
                    w[i] = 1.0 / (1.0 + (res / 2.0) * (res / 2.0));
                }
            }
            vector<double> rr(nb), th(nb);
            for (int i = 0; i < nb; i++) {
                rr[i] = hypot(bp[i].first - ccx, bp[i].second - ccy);
                th[i] = atan2(bp[i].second - ccy, bp[i].first - ccx);
            }
            vector<double> sq(nb);
            for (int i = 0; i < nb; i++) sq[i] = (rr[i] - RR) * (rr[i] - RR);
            nth_element(sq.begin(), sq.begin() + nb / 2, sq.end());
            circRms = sqrt(sq[nb / 2]);
            vector<double> we = w;
            double esol[3] = {0, 0, 0};
            for (int it = 0; it < 4; it++) {
                double S[3][4] = {};
                for (int i = 0; i < nb; i++) {
                    double row[3] = {1.0, cos(2 * th[i]), sin(2 * th[i])};
                    double be = 1.0 / (rr[i] * rr[i]);
                    for (int a = 0; a < 3; a++) {
                        for (int b2 = 0; b2 < 3; b2++) S[a][b2] += we[i] * row[a] * row[b2];
                        S[a][3] += we[i] * row[a] * be;
                    }
                }
                solve3(S, esol);
                for (int i = 0; i < nb; i++) {
                    double pred = esol[0] + esol[1] * cos(2 * th[i]) + esol[2] * sin(2 * th[i]);
                    double pr = 1.0 / sqrt(max(pred, 1e-9));
                    double res = fabs(pr - rr[i]);
                    we[i] = 1.0 / (1.0 + (res / 2.0) * (res / 2.0));
                }
            }
            double lam = hypot(esol[1], esol[2]);
            if (esol[0] - lam > 0) {
                double aAx = 1.0 / sqrt(esol[0] - lam);
                double bAx = 1.0 / sqrt(esol[0] + lam);
                fitAb = aAx / bAx;
                vector<double> sqe(nb);
                for (int i = 0; i < nb; i++) {
                    double pred = esol[0] + esol[1] * cos(2 * th[i]) + esol[2] * sin(2 * th[i]);
                    double pr = 1.0 / sqrt(max(pred, 1e-9));
                    sqe[i] = (rr[i] - pr) * (rr[i] - pr);
                }
                nth_element(sqe.begin(), sqe.begin() + nb / 2, sqe.end());
                ellRms = sqrt(sqe[nb / 2]);
            }
        }
    }
    string ans;
    if (nvert == 3) ans = "triangle";
    else if (rectfill >= 0.90 && nvert <= 6) ans = "box";
    else if (rectfill <= 0.65) ans = "triangle";
    else if (nvert == 4 && rectfill > 0.85) ans = "box";
    else {
        int r0 = R, r1 = -1, c0 = C, c1 = -1;
        bool touchLR = false;
        for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
        if (m[r * C + c]) {
                    r0 = min(r0, r); r1 = max(r1, r); c0 = min(c0, c); c1 = max(c1, c);
                    if (c == 0 || c == C - 1) touchLR = true;
        }
        bool darkBg = (br + bg + bb) / 3.0 < 80.0;
        bool wide = (c1 - c0) > (r1 - r0);
        if (darkBg || touchLR) ans = "ellipse";
        else if (wide && (fitAb <= 0 || fitAb < 1.15)) ans = "ellipse";
        else ans = "circle";
        }
    cout << ans << "\n";
    return 0;
}
