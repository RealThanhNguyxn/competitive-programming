#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;

        vector<int> a(n + 1), p(k + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= k; i++) cin >> p[i];

        int x = a[p[1]];  // value on all special indices

        int totalSegments = 0;
        int maxSegmentsInGap = 0;

        auto countSegments = [&](int L, int R) {
            int cnt = 0;
            bool in = false;
            for (int i = L; i <= R; i++) {
                if (a[i] != x) {
                    if (!in) {
                        cnt++;
                        in = true;
                    }
                } else {
                    in = false;
                }
            }
            return cnt;
        };

        int prev = 0;
        for (int i = 1; i <= k; i++) {
            int L = prev + 1;
            int R = p[i] - 1;
            if (L <= R) {
                int cur = countSegments(L, R);
                totalSegments += cur;
                maxSegmentsInGap = max(maxSegmentsInGap, cur);
            }
            prev = p[i];
        }

        // last gap
        if (prev + 1 <= n) {
            int cur = countSegments(prev + 1, n);
            totalSegments += cur;
            maxSegmentsInGap = max(maxSegmentsInGap, cur);
        }

        cout << max(totalSegments, 2 * maxSegmentsInGap) << '\n';
    }

    return 0;
}