#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        int N = 2 * n;
        vector<int> a(N);
        for (int i = 0; i < N; i++) cin >> a[i];

        vector<int> pos1(n, -1), pos2(n, -1);
        for (int i = 0; i < N; i++) {
            if (pos1[a[i]] < 0) pos1[a[i]] = i;
            else pos2[a[i]] = i;
        }
        vector<int> s(n);
        for (int v = 0; v < n; v++) s[v] = pos1[v] + pos2[v];

        vector<int> d1(N), d2(N);
        for (int i = 0, l = 0, r = -1; i < N; i++) {
            int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
            while (0 <= i - k && i + k < N && a[i - k] == a[i + k]) k++;
            d1[i] = k--;
            if (i + k > r) { l = i - k; r = i + k; }
        }
        for (int i = 0, l = 0, r = -1; i < N; i++) {
            int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
            while (0 <= i - k - 1 && i + k < N && a[i - k - 1] == a[i + k]) k++;
            d2[i] = k--;
            if (i + k > r) { l = i - k - 1; r = i + k; }
        }

        const int INF = INT_MAX;
        int Smax = 2 * N - 2;
        vector<int> minL(Smax + 2, INF);
        for (int c = 0; c < N; c++) minL[2 * c] = c - (d1[c] - 1);
        for (int i = 1; i < N; i++) if (d2[i] >= 1) minL[2 * i - 1] = i - d2[i];

        vector<char> ok(n);
        for (int v = 0; v < n; v++) {
            int S = s[v];
            ok[v] = (S <= Smax && minL[S] != INF && pos1[v] >= minL[S]);
        }

        vector<int> R(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            if (!ok[i]) R[i] = 0;
            else if (i + 1 < n && s[i] == s[i + 1] && R[i + 1] > 0) R[i] = R[i + 1] + 1;
            else R[i] = 1;
        }

        int ans = R[0];
        for (int c = 0; c < N; c++) {
            int S = 2 * c, w = a[c];
            int LR0 = (n > 0 && s[0] == S) ? R[0] : 0;
            if (LR0 < w) continue;
            int LRw1 = 0;
            if (w + 1 < n && s[w + 1] == S) LRw1 = R[w + 1];
            int cand = w + 1 + LRw1;
            if (cand > n) cand = n;
            if (cand > ans) ans = cand;
        }

        cout << ans << '\n';
    }
    return 0;
}
