#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        int SQ = (int)std::sqrt((double)n) + 2;
        long long ans = 0;

        // Count pairs where a[j] <= SQ
        for (int i = 1; i <= n; i++) {
            long long ai = a[i];
            int maxv = min(SQ, (int)((n - i) / ai));
            for (int v = 1; v <= maxv; v++) {
                int j = (int)(i + ai * v);
                if (a[j] == v) ans++;
            }
        }

        // Count remaining pairs where a[j] > SQ (so a[i] must be <= SQ)
        for (int j = 1; j <= n; j++) {
            long long aj = a[j];
            if (aj <= SQ) continue;
            int maxx = min(SQ, (int)((j - 1) / aj));
            for (int x = 1; x <= maxx; x++) {
                int i = (int)(j - aj * x);
                if (a[i] == x) ans++;
            }
        }

        cout << ans << '\n';
    }
    return 0;
}
