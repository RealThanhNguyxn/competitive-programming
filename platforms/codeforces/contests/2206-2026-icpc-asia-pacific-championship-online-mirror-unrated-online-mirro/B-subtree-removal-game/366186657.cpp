#include <bits/stdc++.h>
using namespace std;

static inline int sgn(int x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> parent(n + 1, 0), childCnt(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        cin >> parent[i];
        childCnt[parent[i]]++;
    }

    vector<int> sum(n + 1), d(n + 1);

    auto check = [&](int v) -> bool {
        fill(sum.begin(), sum.end(), 0);

        for (int i = n; i >= 1; --i) {
            if (childCnt[i] == 0) {
                // original leaf
                d[i] = (i <= v ? 1 : -1);
            } else {
                d[i] = sgn(sum[i]);
            }

            if (i > 1) sum[parent[i]] += d[i];
        }

        return d[1] >= 0;
    };

    int lo = 1, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }

    cout << lo << '\n';
    return 0;
}