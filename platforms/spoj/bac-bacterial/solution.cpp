
#include <bits/stdc++.h>
using namespace std;

struct Point {
    double x, y;
};

const double EPS = 1e-9;

inline double value(const Point& p, double a, double b, double c) {
    return a * p.x + b * p.y - c;
}

// Cut polygon by a*x + b*y <= c
vector<Point> cut(const vector<Point>& poly,
                  double a, double b, double c) {
    vector<Point> res;

    int m = (int)poly.size();
    if (m == 0) return res;

    res.reserve(m + 1);

    for (int k = 0; k < m; ++k) {
        const Point& p = poly[k];
        const Point& q = poly[(k + 1) % m];

        double fp = value(p, a, b, c) - EPS;
        double fq = value(q, a, b, c) - EPS;

        bool inP = (fp <= 0.0);
        bool inQ = (fq <= 0.0);

        if (inP && inQ) {
            res.push_back(q);
        }
        else if (inP && !inQ) {
            double t = fp / (fp - fq);

            res.push_back({
                p.x + t * (q.x - p.x),
                p.y + t * (q.y - p.y)
            });
        }
        else if (!inP && inQ) {
            double t = fp / (fp - fq);

            res.push_back({
                p.x + t * (q.x - p.x),
                p.y + t * (q.y - p.y)
            });

            res.push_back(q);
        }
    }

    return res;
}

// Shoelace formula
double area(const vector<Point>& poly) {
    int m = (int)poly.size();

    if (m < 3) return 0.0;

    double s = 0.0;

    for (int i = 0; i < m; ++i) {
        int j = (i + 1) % m;

        s += poly[i].x * poly[j].y
           - poly[i].y * poly[j].x;
    }

    return fabs(s) * 0.5;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int w, h;
    bool firstCase = true;

    while (cin >> w >> h) {
        if (w == 0 || h == 0) break;

        int n;
        cin >> n;

        vector<Point> p(n);

        for (int i = 0; i < n; ++i) {
            cin >> p[i].x >> p[i].y;
        }

        vector<pair<int, double>> answer;
        answer.reserve(n);

        for (int i = 0; i < n; ++i) {

            // Entire rectangular plate
            vector<Point> cell = {
                {0.0, 0.0},
                {(double)w, 0.0},
                {(double)w, (double)h},
                {0.0, (double)h}
            };

            // Process nearer bacteria first
            vector<pair<double, int>> order;
            order.reserve(n - 1);

            for (int j = 0; j < n; ++j) {
                if (j == i) continue;

                double dx = p[j].x - p[i].x;
                double dy = p[j].y - p[i].y;

                order.push_back({
                    dx * dx + dy * dy, j
                });
            }

            sort(order.begin(), order.end());

            for (const auto& item : order) {
                int j = item.second;

                // Perpendicular bisector
                double a = 2.0 * (p[j].x - p[i].x);
                double b = 2.0 * (p[j].y - p[i].y);

                double c = p[j].x * p[j].x
                         + p[j].y * p[j].y
                         - p[i].x * p[i].x
                         - p[i].y * p[i].y;

                double mn = numeric_limits<double>::infinity();
                double mx = -numeric_limits<double>::infinity();

                for (const Point& v : cell) {
                    double z = value(v, a, b, c);

                    mn = min(mn, z);
                    mx = max(mx, z);
                }

                // Entire polygon is inside
                if (mx <= EPS) continue;

                // Entire polygon is outside
                if (mn > EPS) {
                    cell.clear();
                    break;
                }

                // Clip polygon
                cell = cut(cell, a, b, c);

                if (cell.empty()) break;
            }

            answer.push_back({
                i + 1, area(cell)
            });
        }

        // Sort by descending occupied area
        sort(answer.begin(), answer.end(),
             [](const pair<int, double>& a,
                const pair<int, double>& b) {
                 return a.second > b.second;
             });

        if (!firstCase) cout << '\n';
        firstCase = false;

        cout << fixed << setprecision(2);

        for (const auto& item : answer) {
            cout << setw(3) << setfill('0') << item.first
                 << setfill(' ') << setw(14) << item.second
                 << '\n';
        }
    }

    return 0;
}
