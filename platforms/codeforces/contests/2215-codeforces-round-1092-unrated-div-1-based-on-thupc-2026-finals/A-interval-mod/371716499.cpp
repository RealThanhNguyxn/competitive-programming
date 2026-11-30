#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, k;
        int64 p, q;
        cin >> n >> k >> p >> q;

        vector<int64> prefB(n + 1, 0), prefC(n + 1, 0), prefMin(n + 1, 0);

        for (int i = 1; i <= n; ++i) {
            int64 a;
            cin >> a;

            int64 b = a % p;          // (a % p) % q = a % p because p < q
            int64 c = (a % q) % p;

            prefB[i] = prefB[i - 1] + b;
            prefC[i] = prefC[i - 1] + c;
            prefMin[i] = prefMin[i - 1] + min(b, c);
        }

        int64 totalMin = prefMin[n];
        int64 ans = (1LL << 62);

        for (int r = k; r <= n; ++r) {
            int l = r - k + 1;

            int64 sumB = prefB[r] - prefB[l - 1];
            int64 sumC = prefC[r] - prefC[l - 1];
            int64 sumMin = prefMin[r] - prefMin[l - 1];

            // outside uses min(b_i, c_i), inside must be all-b or all-c
            ans = min(ans, totalMin - sumMin + min(sumB, sumC));
        }

        cout << ans << '\n';
    }

    return 0;
}