#include <bits/stdc++.h>
using namespace std;

struct Rect {
    int x1, x2, y1, y2;
    int qid;
};

struct BIT {
    int n;
    vector<int> bit;
    BIT(int n = 0) { init(n); }
    void init(int n_) {
        n = n_;
        bit.assign(n + 1, 0);
    }
    void add(int idx, int val) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += val;
    }
    int sumPrefix(int idx) const {
        int s = 0;
        for (; idx > 0; idx -= idx & -idx) s += bit[idx];
        return s;
    }
};

// Merge overlapping/touching closed intervals.
vector<pair<int, int>> mergeIntervals(vector<pair<int, int>> iv) {
    if (iv.empty()) return iv;
    sort(iv.begin(), iv.end());
    vector<pair<int, int>> out;
    for (auto& p : iv) {
        if (!out.empty() && p.first <= out.back().second + 1) {
            out.back().second = max(out.back().second, p.second);
        } else {
            out.push_back(p);
        }
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<pair<int, int>> pts(N);
    for (auto& p : pts) cin >> p.first >> p.second;

    vector<Rect> rects;
    vector<long long> ans(Q, 0);

    for (int q = 0; q < Q; q++) {
        int M;
        cin >> M;
        vector<pair<int, int>> v(M);
        for (auto& p : v) cin >> p.first >> p.second;

        struct VEdge { int x, ylo, yhi; };
        struct HEdge { int y, xlo, xhi; };
        vector<VEdge> vedges;
        vector<HEdge> hedges;
        vector<int> ys;
        for (int i = 0; i < M; i++) {
            auto A = v[i];
            auto B = v[(i + 1) % M];
            ys.push_back(A.second);
            if (A.first == B.first) {
                vedges.push_back({A.first, min(A.second, B.second), max(A.second, B.second)});
            } else {
                hedges.push_back({A.second, min(A.first, B.first), max(A.first, B.first)});
            }
        }
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());
        int K = (int)ys.size();

        // Cross-section intervals per slab (between ys[i] and ys[i+1]).
        vector<vector<pair<int, int>>> slabIv(max(0, K - 1));
        for (int i = 0; i + 1 < K; i++) {
            vector<int> xs;
            for (auto& e : vedges) {
                if (e.ylo <= ys[i] && e.yhi >= ys[i + 1]) xs.push_back(e.x);
            }
            sort(xs.begin(), xs.end());
            for (size_t j = 0; j + 1 < xs.size(); j += 2) {
                slabIv[i].push_back({xs[j], xs[j + 1]});
            }
        }

        auto hedgesAt = [&](int y) {
            vector<pair<int, int>> out;
            for (auto& e : hedges)
                if (e.y == y) out.push_back({e.xlo, e.xhi});
            return out;
        };

        // Rows ys[i]: union of slab above, slab below, horizontal edges.
        for (int i = 0; i < K; i++) {
            vector<pair<int, int>> rowIv = hedgesAt(ys[i]);
            if (i < K - 1) rowIv.insert(rowIv.end(), slabIv[i].begin(), slabIv[i].end());
            if (i > 0) rowIv.insert(rowIv.end(), slabIv[i - 1].begin(), slabIv[i - 1].end());
            for (auto& p : mergeIntervals(rowIv)) {
                rects.push_back({p.first, p.second, ys[i], ys[i], q});
            }
            // Slab interior rows.
            if (i < K - 1 && ys[i] + 1 <= ys[i + 1] - 1) {
                for (auto& p : slabIv[i]) {
                    rects.push_back({p.first, p.second, ys[i] + 1, ys[i + 1] - 1, q});
                }
            }
        }
    }

    // Offline counting: sort points by x; sweep rectangle events.
    vector<int> allY;
    allY.reserve(N);
    for (auto& p : pts) allY.push_back(p.second);
    sort(allY.begin(), allY.end());
    allY.erase(unique(allY.begin(), allY.end()), allY.end());

    sort(pts.begin(), pts.end());
    struct Event {
        int x;
        int sign;
        int y1, y2;
        int qid;
    };
    vector<Event> events;
    events.reserve(rects.size() * 2);
    for (auto& r : rects) {
        events.push_back({r.x2, +1, r.y1, r.y2, r.qid});
        events.push_back({r.x1 - 1, -1, r.y1, r.y2, r.qid});
    }
    sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.x < b.x; });

    BIT bit((int)allY.size() + 2);
    size_t ptr = 0;
    for (auto& ev : events) {
        while (ptr < pts.size() && pts[ptr].first <= ev.x) {
            int yi = (int)(lower_bound(allY.begin(), allY.end(), pts[ptr].second) - allY.begin()) + 1;
            bit.add(yi, 1);
            ptr++;
        }
        int hi = (int)(upper_bound(allY.begin(), allY.end(), ev.y2) - allY.begin());
        int lo = (int)(lower_bound(allY.begin(), allY.end(), ev.y1) - allY.begin());
        int cnt = bit.sumPrefix(hi) - bit.sumPrefix(lo);
        ans[ev.qid] += (long long)ev.sign * cnt;
    }

    for (int q = 0; q < Q; q++) cout << ans[q] << "\n";
    return 0;
}
