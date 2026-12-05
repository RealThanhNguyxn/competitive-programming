#include <bits/stdc++.h>
using namespace std;

static inline long long g(long long len) {
    // contribution of a run of consecutive edges of length len:
    // component has (len+1) nodes => C(len+1, 2) = len*(len+1)/2
    return len * (len + 1) / 2;
}

struct SpanDS {
    // store disjoint segments [l, r] of consecutive edge positions
    map<int,int> seg;
    long long f = 0;

    void addPoint(int x) {
        auto it = seg.upper_bound(x);

        // check if already inside previous segment
        if (it != seg.begin()) {
            auto itL = prev(it);
            if (itL->second >= x) return; // already present
        }

        bool linkLeft = false, linkRight = false;
        map<int,int>::iterator itLeft = seg.end(), itRight = seg.end();

        if (it != seg.begin()) {
            itLeft = prev(it);
            if (itLeft->second == x - 1) linkLeft = true;
        }
        if (it != seg.end() && it->first == x + 1) {
            itRight = it;
            linkRight = true;
        }

        if (linkLeft && linkRight) {
            int l0 = itLeft->first, r0 = itLeft->second;
            int l1 = itRight->first, r1 = itRight->second;
            f -= g(r0 - l0 + 1);
            f -= g(r1 - l1 + 1);
            seg.erase(itLeft);
            seg.erase(itRight);
            seg[l0] = r1;
            f += g(r1 - l0 + 1);
        } else if (linkLeft) {
            int l0 = itLeft->first, r0 = itLeft->second;
            f -= g(r0 - l0 + 1);
            itLeft->second = r0 + 1;
            f += g(itLeft->second - l0 + 1);
        } else if (linkRight) {
            int l1 = itRight->first, r1 = itRight->second;
            f -= g(r1 - l1 + 1);
            seg.erase(itRight);
            seg[x] = r1;
            f += g(r1 - x + 1);
        } else {
            seg[x] = x;
            f += g(1);
        }
    }

    void delPoint(int x) {
        auto it = seg.upper_bound(x);
        if (it == seg.begin()) return;
        --it;
        int l = it->first, r = it->second;
        if (r < x) return; // not present

        f -= g(r - l + 1);
        seg.erase(it);

        if (l == r) {
            return;
        } else if (x == l) {
            seg[l + 1] = r;
            f += g(r - (l + 1) + 1);
        } else if (x == r) {
            seg[l] = r - 1;
            f += g((r - 1) - l + 1);
        } else {
            seg[l] = x - 1;
            seg[x + 1] = r;
            f += g((x - 1) - l + 1);
            f += g(r - (x + 1) + 1);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<int> a(n + 1);
        vector< set<int> > pos(n + 1);

        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            pos[a[i]].insert(i);
        }

        vector<SpanDS> ds(n + 1);
        vector<int> cntSpan(n + 1, 0);
        set<int> active;

        auto removeValueState = [&](int v) {
            auto &S = pos[v];
            if ((int)S.size() >= 2) {
                int mn = *S.begin();
                int mx = *S.rbegin();
                int d = mx - mn;
                ds[d].delPoint(mn);
                cntSpan[d]--;
                if (cntSpan[d] == 0) active.erase(d);
            }
        };
        auto addValueState = [&](int v) {
            auto &S = pos[v];
            if ((int)S.size() >= 2) {
                int mn = *S.begin();
                int mx = *S.rbegin();
                int d = mx - mn;
                ds[d].addPoint(mn);
                cntSpan[d]++;
                active.insert(d);
            }
        };

        // init all values
        for (int v = 1; v <= n; v++) {
            addValueState(v);
        }

        for (int _ = 0; _ < q; _++) {
            int i, x;
            cin >> i >> x;
            int old = a[i];

            if (old != x) {
                // old value
                removeValueState(old);
                pos[old].erase(i);
                addValueState(old);

                // new value
                removeValueState(x);
                pos[x].insert(i);
                addValueState(x);

                a[i] = x;
            }

            if (active.empty()) {
                cout << "0 0\n";
            } else {
                int D = *active.rbegin();
                cout << D << ' ' << ds[D].f << "\n";
            }
        }
    }
    return 0;
}