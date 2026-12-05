#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

struct Line {
    int64 m, n;  // y = m x + n
    i128 eval(int64 x) const { return (i128)m * x + n; }
};

// l2 is unnecessary between l1 and l3 (slopes strictly increasing, maximum hull).
bool bad(const Line& l1, const Line& l2, const Line& l3) {
    // x12 >= x23  <=>  (n2-n1)(m2-m3) >= (n3-n2)(m1-m2)
    i128 left = (i128)(l2.n - l1.n) * (l2.m - l3.m);
    i128 right = (i128)(l3.n - l2.n) * (l1.m - l2.m);
    return left >= right;
}

vector<Line> mergeHulls(const vector<Line>& a, const vector<Line>& b) {
    vector<Line> merged;
    merged.reserve(a.size() + b.size());
    size_t i = 0, j = 0;
    while (i < a.size() || j < b.size()) {
        Line cur;
        if (j == b.size() || (i < a.size() && a[i].m < b[j].m)) {
            cur = a[i++];
        } else if (i == a.size() || b[j].m < a[i].m) {
            cur = b[j++];
        } else {  // equal slopes: keep larger intercept
            cur = a[i].n >= b[j].n ? a[i] : b[j];
            i++;
            j++;
        }
        if (!merged.empty() && merged.back().m == cur.m) {
            if (cur.n > merged.back().n) merged.back() = cur;
            continue;
        }
        merged.push_back(cur);
    }
    vector<Line> hull;
    for (auto& ln : merged) {
        while (hull.size() >= 2 && bad(hull[hull.size() - 2], hull[hull.size() - 1], ln)) {
            hull.pop_back();
        }
        hull.push_back(ln);
    }
    return hull;
}

i128 queryHull(const vector<Line>& hull, int64 x) {
    int lo = 0, hi = (int)hull.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (hull[mid + 1].eval(x) >= hull[mid].eval(x)) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return hull[lo].eval(x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<Line> lines(N);
    for (auto& ln : lines) cin >> ln.m >> ln.n;

    int SZ = 1;
    while (SZ < N) SZ <<= 1;
    vector<vector<Line>> seg(2 * SZ);
    for (int i = 0; i < N; i++) seg[SZ + i] = {lines[i]};
    for (int i = SZ - 1; i >= 1; i--) {
        seg[i] = mergeHulls(seg[2 * i], seg[2 * i + 1]);
    }

    int Q;
    cin >> Q;
    while (Q--) {
        int L, R;
        int64 x, y;
        cin >> L >> R >> x >> y;
        int l = L - 1 + SZ;
        int r = R - 1 + SZ;
        bool ok = false;
        while (l <= r && !ok) {
            if (l % 2 == 1) {
                if (!seg[l].empty() && queryHull(seg[l], x) > y) ok = true;
                l++;
            }
            if (r % 2 == 0) {
                if (!seg[r].empty() && queryHull(seg[r], x) > y) ok = true;
                r--;
            }
            l /= 2;
            r /= 2;
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}
