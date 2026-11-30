#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> head(n + 2, -1);
        vector<int> nxt(n);
        vector<int> py(n);
        vector<int> cntY(n + 2, 0);

        for (int i = 0; i < n; i++) {
            int x, y;
            cin >> x >> y;

            py[i] = y;
            nxt[i] = head[x];
            head[x] = i;

            cntY[y]++;
        }

        vector<int> ys;
        ys.reserve(n);

        for (int y = 1; y <= n; y++) {
            if (cntY[y] > 0) ys.push_back(y);
        }

        int m = (int)ys.size();

        int rightMin = 1;
        while (rightMin <= n && cntY[rightMin] == 0) rightMin++;

        int rightMax = n;
        while (rightMax >= 1 && cntY[rightMax] == 0) rightMax--;

        int leftMin = n + 1;
        int leftMax = 0;

        int leftCnt = 0;
        int rightCnt = n;

        long long ans = 0;

        for (int x = 1; x <= n; x++) {
            if (head[x] == -1) continue;

            for (int id = head[x]; id != -1; id = nxt[id]) {
                int y = py[id];

                leftCnt++;
                rightCnt--;

                leftMin = min(leftMin, y);
                leftMax = max(leftMax, y);

                cntY[y]--;
            }

            if (rightCnt == 0) break;

            while (rightMin <= n && cntY[rightMin] == 0) rightMin++;
            while (rightMax >= 1 && cntY[rightMax] == 0) rightMax--;

            int low = max(leftMin, rightMin);
            int high = min(leftMax, rightMax);

            // Count j such that:
            // ys[j - 1] >= low
            // ys[j] <= high
            int p = lower_bound(ys.begin(), ys.end(), low) - ys.begin();
            int q = upper_bound(ys.begin(), ys.end(), high) - ys.begin() - 1;

            int L = max(1, p + 1);
            int R = min(m - 1, q);

            if (L <= R) {
                ans += R - L + 1;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}