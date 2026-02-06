#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    const long long INF = (1LL<<60);
    const int B = 320; // intended bound

    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        string s;
        cin >> s;

        vector<long long> f(B, INF);
        f[0] = 0;

        vector<long long> ans(n);

        for (int i = 0; i < n; i++) {
            // key in room i+1? (room index = i+1, string index = i)
            if (s[i] == '1') {
                for (int j = B - 2; j >= 0; j--) {
                    f[j + 1] = min(f[j + 1], f[j]);
                }
            }

            vector<long long> nf(B, INF);
            for (int j = 0; j < B; j++) {
                if (f[j] >= INF/2) continue;

                long long shuttle = (j == 0 ? 1LL : (2LL * j - 1));

                // wait for auto-open
                nf[j] = min(nf[j], max(f[j], (long long)a[i]) + shuttle);

                // use a key to open now
                if (j > 0) {
                    nf[j - 1] = min(nf[j - 1], f[j] + shuttle);
                }
            }

            ans[i] = nf[0];
            f.swap(nf);
        }

        for (int i = 0; i < n; i++) {
            cout << ans[i] << (i + 1 == n ? '\n' : ' ');
        }
    }
    return 0;
}
