#include <bits/stdc++.h>
using namespace std;

bool can_make_mex(int k, const vector<int>& a) {
    multiset<int> ms(a.begin(), a.end());

    for (int x = k - 1; x >= 0; x--) {
        auto exact = ms.find(x);

        if (exact != ms.end()) {
            ms.erase(exact);
        } else {
            // Need v >= 2*x + 1
            auto it = ms.lower_bound(2 * x + 1);

            if (it == ms.end()) {
                return false;
            }

            ms.erase(it);
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        int lo = 0, hi = n + 1;

        while (hi - lo > 1) {
            int mid = (lo + hi) / 2;

            if (can_make_mex(mid, a)) {
                lo = mid;
            } else {
                hi = mid;
            }
        }

        cout << lo << '\n';
    }

    return 0;
}