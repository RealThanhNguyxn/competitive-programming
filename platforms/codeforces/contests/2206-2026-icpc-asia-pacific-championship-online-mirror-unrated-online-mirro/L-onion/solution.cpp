#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

struct Chunk {
    int64 L, R; // current x-range of this arithmetic progression, step = U
};

struct Line {
    int64 beta;
    vector<Chunk> chunks;
};

struct Cand {
    int64 x, y;
    int line_id;
    int mask; // 1 = left endpoint, 2 = right endpoint, 3 = single point
};

static int64 N, A, B, K;
static int64 U, V;

static inline int64 floor_div(int64 a, int64 b) {
    // b > 0
    if (a >= 0) return a / b;
    return - ((-a + b - 1) / b);
}

static inline i128 cross(const Cand& a, const Cand& b, const Cand& c) {
    return (i128)(b.x - a.x) * (c.y - a.y) - (i128)(b.y - a.y) * (c.x - a.x);
}

static inline int64 get_y(int64 beta, int64 x) {
    // points on a line satisfy U*y - V*x = beta
    return (V * x + beta) / U;
}

static bool line_nonempty(const Line& ln) {
    for (const auto& ch : ln.chunks) {
        if (ch.L <= ch.R) return true;
    }
    return false;
}

static pair<int64,int64> line_left_right(const Line& ln) {
    int64 mn = (1LL << 62), mx = -(1LL << 62);
    for (const auto& ch : ln.chunks) {
        if (ch.L <= ch.R) {
            mn = min(mn, ch.L);
            mx = max(mx, ch.R);
        }
    }
    return {mn, mx};
}

static void clear_line(Line& ln) {
    for (auto& ch : ln.chunks) {
        ch.L = 1;
        ch.R = 0;
    }
}

static void pop_left(Line& ln) {
    int idx = -1;
    int64 best = (1LL << 62);
    for (int i = 0; i < (int)ln.chunks.size(); ++i) {
        auto [L, R] = ln.chunks[i];
        if (L <= R && L < best) {
            best = L;
            idx = i;
        }
    }
    if (idx != -1) ln.chunks[idx].L += U;
}

static void pop_right(Line& ln) {
    int idx = -1;
    int64 best = -(1LL << 62);
    for (int i = 0; i < (int)ln.chunks.size(); ++i) {
        auto [L, R] = ln.chunks[i];
        if (L <= R && R > best) {
            best = R;
            idx = i;
        }
    }
    if (idx != -1) ln.chunks[idx].R -= U;
}

static vector<Cand> convex_hull_with_collinear(vector<Cand> pts) {
    sort(pts.begin(), pts.end(), [](const Cand& a, const Cand& b) {
        if (a.x != b.x) return a.x < b.x;
        if (a.y != b.y) return a.y < b.y;
        if (a.line_id != b.line_id) return a.line_id < b.line_id;
        return a.mask < b.mask;
    });

    if ((int)pts.size() <= 1) return pts;

    vector<Cand> lower, upper;
    for (const auto& p : pts) {
        while ((int)lower.size() >= 2 &&
               cross(lower[(int)lower.size() - 2], lower.back(), p) < 0) {
            lower.pop_back();
        }
        lower.push_back(p);
    }

    for (int i = (int)pts.size() - 1; i >= 0; --i) {
        const auto& p = pts[i];
        while ((int)upper.size() >= 2 &&
               cross(upper[(int)upper.size() - 2], upper.back(), p) < 0) {
            upper.pop_back();
        }
        upper.push_back(p);
    }

    vector<Cand> hull = lower;
    for (int i = 1; i + 1 < (int)upper.size(); ++i) {
        hull.push_back(upper[i]);
    }
    return hull;
}

static int64 hull_area2(const vector<Cand>& hull) {
    if ((int)hull.size() < 3) return 0;
    i128 s = 0;
    int m = (int)hull.size();
    for (int i = 0; i < m; ++i) {
        const auto& p = hull[i];
        const auto& q = hull[(i + 1) % m];
        s += (i128)p.x * q.y - (i128)q.x * p.y;
    }
    if (s < 0) s = -s;
    return (int64)s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> A >> B >> K;

    // Small edge case: direct build is trivial here.
    if (N <= 2) {
        vector<pair<int64,int64>> pts;
        for (int64 x = 0; x < N; ++x) {
            pts.push_back({x, (A * x + B) % N});
        }
        for (int step = 0; step < K; ++step) {
            if (pts.empty()) {
                cout << 0 << '\n';
                continue;
            }
            if ((int)pts.size() <= 2) {
                cout << 0 << '\n';
                pts.clear();
                continue;
            }
            vector<Cand> cands;
            for (int i = 0; i < (int)pts.size(); ++i) {
                cands.push_back({pts[i].first, pts[i].second, i, 3});
            }
            auto hull = convex_hull_with_collinear(cands);
            cout << hull_area2(hull) << '\n';

            vector<int> on(pts.size(), 0);
            for (auto& p : hull) on[p.line_id] = 1;

            vector<pair<int64,int64>> nxt;
            for (int i = 0; i < (int)pts.size(); ++i) {
                if (!on[i]) nxt.push_back(pts[i]);
            }
            pts.swap(nxt);
        }
        return 0;
    }

    int64 r = sqrt((long double)N);
    while (r * r < N) ++r;

    // Find u, v from two of the first r+1 points landing in the same y-bucket.
    vector<int64> seen(r, -1);
    int64 j = -1, k = -1, yj = -1, yk = -1;
    for (int64 i = 0; i <= r; ++i) {
        int64 y = (A * i + B) % N;
        int64 bucket = y / r;
        if (seen[bucket] != -1) {
            j = seen[bucket];
            k = i;
            yj = (A * j + B) % N;
            yk = y;
            break;
        }
        seen[bucket] = i;
    }

    U = k - j;
    V = yk - yj;

    struct RawChunk {
        int64 beta, L, R;
    };
    vector<RawChunk> raw;

    // Build all collinear chunks.
    for (int64 s = 0; s < U; ++s) {
        int64 ys = (A * s + B) % N;
        int64 m = (N - 1 - s) / U;
        int64 t = 0;
        while (t <= m) {
            int64 cur = floor_div(ys + t * V, N);
            int64 t1;
            if (V > 0) {
                t1 = (((cur + 1) * N - 1 - ys) / V);
            } else if (V < 0) {
                t1 = ((ys - cur * N) / (-V));
            } else {
                t1 = m;
            }
            if (t1 > m) t1 = m;

            int64 L = s + U * t;
            int64 R = s + U * t1;
            int64 beta = U * ys - V * s - U * N * cur;
            raw.push_back({beta, L, R});

            t = t1 + 1;
        }
    }

    sort(raw.begin(), raw.end(), [](const RawChunk& a, const RawChunk& b) {
        if (a.beta != b.beta) return a.beta > b.beta; // top to bottom
        return a.L < b.L;
    });

    // Merge chunks on the same geometric line.
    vector<Line> lines;
    for (auto& ch : raw) {
        if (!lines.empty() && lines.back().beta == ch.beta) {
            lines.back().chunks.push_back({ch.L, ch.R});
        } else {
            lines.push_back({ch.beta, {{ch.L, ch.R}}});
        }
    }

    for (int step = 0; step < K; ++step) {
        vector<int> ids;
        ids.reserve(lines.size());
        for (int i = 0; i < (int)lines.size(); ++i) {
            if (line_nonempty(lines[i])) ids.push_back(i);
        }

        if (ids.empty()) {
            cout << 0 << '\n';
            continue;
        }

        int top = ids.front();
        int bottom = ids.back();

        if (top == bottom) {
            cout << 0 << '\n';
            clear_line(lines[top]);
            continue;
        }

        vector<Cand> cands;
        cands.reserve(ids.size() * 2);

        vector<pair<int64,int64>> info(lines.size(), {0, 0});
        vector<char> single(lines.size(), 0);

        for (int id : ids) {
            auto [lx, rx] = line_left_right(lines[id]);
            info[id] = {lx, rx};
            single[id] = (lx == rx);

            int64 ly = get_y(lines[id].beta, lx);
            if (lx == rx) {
                cands.push_back({lx, ly, id, 3});
            } else {
                int64 ry = get_y(lines[id].beta, rx);
                cands.push_back({lx, ly, id, 1});
                cands.push_back({rx, ry, id, 2});
            }
        }

        auto hull = convex_hull_with_collinear(cands);
        cout << hull_area2(hull) << '\n';

        vector<int> mark(lines.size(), 0);
        for (const auto& p : hull) {
            mark[p.line_id] |= p.mask;
        }

        // Entire topmost and bottommost lines disappear.
        clear_line(lines[top]);
        clear_line(lines[bottom]);

        // Interior lines lose boundary endpoints that lie on the hull.
        for (int t = 1; t + 1 < (int)ids.size(); ++t) {
            int id = ids[t];
            if (!line_nonempty(lines[id])) continue;
            if (mark[id] == 0) continue;

            if (single[id]) {
                pop_left(lines[id]); // remove the only point once
            } else {
                if (mark[id] & 1) pop_left(lines[id]);
                if (mark[id] & 2) pop_right(lines[id]);
            }
        }
    }

    return 0;
}