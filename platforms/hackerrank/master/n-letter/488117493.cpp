#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

struct Vec {
    int64 x, y;
    int id;
};

int64 cross(const Vec& a, const Vec& b) { return a.x * b.y - a.y * b.x; }
int64 dot(const Vec& a, const Vec& b) { return a.x * b.x + a.y * b.y; }
int half(const Vec& a) { return (a.y > 0 || (a.y == 0 && a.x > 0)) ? 0 : 1; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int64> X(N), Y(N);
    for (int i = 0; i < N; i++) cin >> X[i] >> Y[i];

    // cnt[B][C] = number of A with cross(C-B, A-B) < 0 and dot(C-B, A-B) >= 0.
    vector<vector<int>> cnt(N, vector<int>(N, 0));
    vector<Vec> v;
    v.reserve(max(0, N - 1));
    for (int B = 0; B < N; B++) {
        v.clear();
        for (int i = 0; i < N; i++) {
            if (i == B) continue;
            v.push_back({X[i] - X[B], Y[i] - Y[B], i});
        }
        sort(v.begin(), v.end(), [](const Vec& a, const Vec& b) {
            int ha = half(a), hb = half(b);
            if (ha != hb) return ha < hb;
            return cross(a, b) > 0;
        });
        int M = (int)v.size();
        if (M == 0) continue;
        vector<Vec> w(2 * M);
        for (int i = 0; i < 2 * M; i++) w[i] = v[i % M];
        // Process one direction group at a time; the window excludes same-direction
        // copies so angle diffs stay strictly inside (0, 2pi).
        int lo = 0;
        for (int g0 = 0; g0 < M;) {
            int g1 = g0 + 1;
            while (g1 < M && cross(v[g0], v[g1]) == 0 && dot(v[g0], v[g1]) > 0) g1++;
            const Vec& e = v[g0];
            int winEnd = g0 + M;
            if (lo < g1) lo = g1;
            // Qualifying A: angle diff in [3pi/2, 2pi) <=> cross(e, a) < 0 and dot(e, a) >= 0.
            while (lo < winEnd && !(cross(e, w[lo]) < 0 && dot(e, w[lo]) >= 0)) lo++;
            for (int g = g0; g < g1; g++) cnt[B][v[g].id] = winEnd - lo;
            g0 = g1;
        }
    }

    int64 ans = 0;
    for (int B = 0; B < N; B++) {
        for (int C = B + 1; C < N; C++) {
            ans += (int64)cnt[B][C] * cnt[C][B];
        }
    }
    cout << ans << "\n";
    return 0;
}
