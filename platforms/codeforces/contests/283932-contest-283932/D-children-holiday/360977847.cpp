#include <bits/stdc++.h>
using namespace std;

struct Assistant {
    long long t, z, y;
};

static inline long long made_in_time(long long T, const Assistant& a) {
    long long cycle = a.t * a.z + a.y;
    long long full = T / cycle;
    long long rem  = T % cycle;
    long long extra = min(a.z, rem / a.t);
    return full * a.z + extra;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;
    vector<Assistant> a(n);
    for (int i = 0; i < n; i++) cin >> a[i].t >> a[i].z >> a[i].y;

    if (m == 0) {
        cout << 0 << "\n";
        for (int i = 0; i < n; i++) {
            cout << 0 << (i + 1 == n ? '\n' : ' ');
        }
        return 0;
    }

    auto can = [&](long long T) -> bool {
        long long total = 0;
        for (int i = 0; i < n; i++) {
            total += made_in_time(T, a[i]);
            if (total >= m) return true;
        }
        return total >= m;
    };

    long long lo = -1, hi = 1;
    while (!can(hi)) hi <<= 1;

    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (can(mid)) hi = mid;
        else lo = mid;
    }

    long long T = hi;
    vector<long long> ans(n, 0);
    long long remaining = m;

    for (int i = 0; i < n; i++) {
        long long cap = made_in_time(T, a[i]);
        long long take = min(cap, remaining);
        ans[i] = take;
        remaining -= take;
    }

    cout << T << "\n";
    for (int i = 0; i < n; i++) {
        cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    }

    return 0;
}
