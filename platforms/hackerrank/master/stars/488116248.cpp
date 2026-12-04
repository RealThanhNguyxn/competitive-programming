#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

struct Pt {
    int64 x, y;
    int w;
};

i128 cross(const Pt& o, const Pt& a, const Pt& b) {
    return (i128)(a.x - o.x) * (b.y - o.y) - (i128)(a.y - o.y) * (b.x - o.x);
}

int half(const Pt& o, const Pt& a) {
    // 0 for angles in [0, pi), 1 for [pi, 2pi), measured from o.
    int64 dx = a.x - o.x, dy = a.y - o.y;
    if (dy > 0 || (dy == 0 && dx > 0)) return 0;
    return 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<Pt> p(n);
    int64 total = 0;
    for (auto& pt : p) {
        cin >> pt.x >> pt.y >> pt.w;
        total += pt.w;
    }
    int64 best = total;  // minimal |total - 2S|
    auto consider = [&](int64 s) {
        if (s <= 0 || s >= total) return;
        best = min(best, llabs(total - 2 * s));
    };
    vector<int> idx;
    idx.reserve(max(0, n - 1));
    for (int i = 0; i < n; i++) {
        idx.clear();
        for (int j = 0; j < n; j++)
            if (j != i) idx.push_back(j);
        sort(idx.begin(), idx.end(), [&](int a, int b) {
            int ha = half(p[i], p[a]), hb = half(p[i], p[b]);
            if (ha != hb) return ha < hb;
            return cross(p[i], p[a], p[b]) > 0;
        });
        int m = (int)idx.size();
        if (m == 0) continue;
        // Sweep j; maintain sum of weights strictly left of directed line i->j.
        int64 leftSum = 0;
        int ptr = 0;
        for (int j = 0; j < m; j++) {
            if (ptr < j + 1) {
                ptr = j + 1;
                leftSum = 0;
            }
            while (ptr < j + m && cross(p[i], p[idx[j]], p[idx[ptr % m]]) > 0) {
                leftSum += p[idx[ptr % m]].w;
                ptr++;
            }
            consider(leftSum);
            consider(leftSum + p[i].w);
            consider(leftSum + p[idx[j]].w);
            consider(leftSum + p[i].w + p[idx[j]].w);
            // Move j out of the window for the next step.
            if (ptr > j + 1) leftSum -= p[idx[(j + 1) % m]].w;
        }
    }
    cout << (total - best) / 2 << "\n";
    return 0;
}
