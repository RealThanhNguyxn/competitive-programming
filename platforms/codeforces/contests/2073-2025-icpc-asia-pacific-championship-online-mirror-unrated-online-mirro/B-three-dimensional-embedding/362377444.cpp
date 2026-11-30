#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y, z;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
};

static inline void add_pt(vector<Point>& poly, const Point& p) {
    if (poly.empty() || !(poly.back() == p)) poly.push_back(p);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> A(m), B(m);
    vector<int> deg(n, 0);
    for (int i = 0; i < m; i++) {
        cin >> A[i] >> B[i];
        --A[i]; --B[i];
        deg[A[i]]++;
        deg[B[i]]++;
    }

    // Choose d ~ floor(sqrt(n)/3), then increase if x-bound would exceed 400
    int d = max(1, (int)floor(sqrt((double)n) / 3.0));
    auto cols_calc = [&](int dd) { return (n + dd - 1) / dd; };

    int cols = cols_calc(d);
    // Need max x used <= 400:
    // vertex x = 1 + 3*(cols-1); gadget uses x+1 at most => 3*cols - 1 <= 400 => cols <= 133
    while (cols > 133) {
        d++;
        cols = cols_calc(d);
    }

    vector<int> col(n), row(n), X(n), Y(n);
    for (int i = 0; i < n; i++) {
        col[i] = i / d;
        row[i] = i % d;
        X[i] = 1 + 3 * col[i];
        Y[i] = 2 + 5 * row[i];
    }

    auto port_point = [&](int v, int p) -> Point {
        // ports at (x, y + (p-2), 0) for p=0..4 => dy=-2..+2
        return Point{X[v], Y[v] + (p - 2), 0};
    };

    auto gadget_path = [&](int v, int p) -> vector<Point> {
        // Vertex at (x,y,0). 5 ports: y-2, y-1, y, y+1, y+2.
        // Build 5 disjoint "exits" (edges incident share only the vertex point).
        Point V{X[v], Y[v], 0};
        vector<Point> path;
        path.push_back(V);

        if (p == 2) {
            // port is the vertex itself (no extra path)
            return path;
        }
        if (p == 1) {
            path.push_back(Point{X[v], Y[v] - 1, 0});
            return path;
        }
        if (p == 3) {
            path.push_back(Point{X[v], Y[v] + 1, 0});
            return path;
        }
        if (p == 0) {
            path.push_back(Point{X[v] + 1, Y[v], 0});
            path.push_back(Point{X[v] + 1, Y[v] - 2, 0});
            path.push_back(Point{X[v], Y[v] - 2, 0});
            return path;
        }
        // p == 4
        path.push_back(Point{X[v] - 1, Y[v], 0});
        path.push_back(Point{X[v] - 1, Y[v] + 2, 0});
        path.push_back(Point{X[v], Y[v] + 2, 0});
        return path;
    };

    // Assign a unique port (0..4) to each incident edge at each vertex
    vector<int> nextPort(n, 0);
    vector<int> portU(m), portV(m);
    for (int i = 0; i < m; i++) {
        int u = A[i], v = B[i];
        portU[i] = nextPort[u]++;
        portV[i] = nextPort[v]++;
        // Input guarantees deg<=5, so ports won't exceed 4.
    }

    // External edges (between different columns) -> edge-color on contracted graph (columns)
    vector<int> extEdges;
    vector<int> degCol(cols, 0);
    for (int i = 0; i < m; i++) {
        int u = A[i], v = B[i];
        if (col[u] != col[v]) {
            extEdges.push_back(i);
            degCol[col[u]]++;
            degCol[col[v]]++;
        }
    }

    int maxDeg = 0;
    for (int c = 0; c < cols; c++) maxDeg = max(maxDeg, degCol[c]);
    int K = (maxDeg == 0 ? 1 : 2 * maxDeg - 1); // enough colors so greedy always works

    vector<vector<unsigned char>> used(cols, vector<unsigned char>(K, 0));
    vector<int> color(m, -1);

    for (int ei : extEdges) {
        int u = A[ei], v = B[ei];
        int cu = col[u], cv = col[v];
        for (int c = 0; c < K; c++) {
            if (!used[cu][c] && !used[cv][c]) {
                used[cu][c] = used[cv][c] = 1;
                color[ei] = c;
                break;
            }
        }
        // must exist
    }

    vector<vector<int>> byColor(K);
    for (int ei : extEdges) byColor[color[ei]].push_back(ei);

    vector<int> rankInColor(m, -1);
    for (int c = 0; c < K; c++) {
        for (int j = 0; j < (int)byColor[c].size(); j++) {
            rankInColor[byColor[c][j]] = j;
        }
    }

    // y-lines reserved above all gadget rows
    int yBase = 5 * d + 5;

    // Internal edges (within a column): give each column its own z-layers (unique per internal edge)
    vector<int> internalCnt(cols, 0);
    int zInternalBase = 2 * K + 2; // keep above external layers (optional but safe)

    // Output vertex coordinates
    for (int i = 0; i < n; i++) {
        cout << X[i] << " " << Y[i] << "\n";
    }

    // Build and output each edge polyline
    for (int i = 0; i < m; i++) {
        int u = A[i], v = B[i];
        int pu = portU[i], pv = portV[i];

        Point Pu = port_point(u, pu);
        Point Pv = port_point(v, pv);

        vector<Point> poly;

        // gadget path on u side
        {
            auto gu = gadget_path(u, pu);
            for (auto &p : gu) add_pt(poly, p);
        }

        if (col[u] != col[v]) {
            int c = color[i];
            int j = rankInColor[i];

            int z0 = 2 * c + 1;
            int z1 = z0 + 1;
            int yLine = yBase + j;

            // from Pu to lane
            add_pt(poly, Point{Pu.x, Pu.y, z0});
            add_pt(poly, Point{Pu.x - 1, Pu.y, z0});
            add_pt(poly, Point{Pu.x - 1, yLine, z0});
            add_pt(poly, Point{Pu.x - 1, yLine, z1});

            // connect to v side in plane z1 (same yLine)
            add_pt(poly, Point{Pv.x - 1, yLine, z1});

            // descend to Pv
            add_pt(poly, Point{Pv.x - 1, yLine, z0});
            add_pt(poly, Point{Pv.x - 1, Pv.y, z0});
            add_pt(poly, Point{Pv.x, Pv.y, z0});
            add_pt(poly, Point{Pv.x, Pv.y, 0});
        } else {
            int cc = col[u];
            int z0 = zInternalBase + internalCnt[cc]++;
            // from Pu up and shift +1 in x
            add_pt(poly, Point{Pu.x, Pu.y, z0});
            add_pt(poly, Point{Pu.x + 1, Pu.y, z0});
            // connect along y at x+1
            add_pt(poly, Point{Pu.x + 1, Pv.y, z0});
            // shift back to Pv
            add_pt(poly, Point{Pv.x, Pv.y, z0});
            add_pt(poly, Point{Pv.x, Pv.y, 0});
        }

        // reverse gadget path on v side to end at vertex v
        {
            auto gv = gadget_path(v, pv);
            for (int t = (int)gv.size() - 2; t >= 0; t--) {
                add_pt(poly, gv[t]);
            }
        }

        // safety: ensure k within limit (should always be <= 30)
        cout << poly.size() << "\n";
        for (auto &p : poly) {
            cout << p.x << " " << p.y << " " << p.z << "\n";
        }
    }

    return 0;
}
