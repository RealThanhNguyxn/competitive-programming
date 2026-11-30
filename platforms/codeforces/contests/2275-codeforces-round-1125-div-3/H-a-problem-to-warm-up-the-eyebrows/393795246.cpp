#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<vector<long long>> B(n + 2, vector<long long>(m + 2, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) {
                long long a; cin >> a;
                long long b = ((a % MOD) + MOD) % MOD;
                if ((i + j) & 1) b = (MOD - b) % MOD; // B = A * (-1)^{i+j}
                B[i][j] = b;
            }

        long long ans = 0;
        bool nodd = n & 1, modd = m & 1;

        if (nodd && modd) {
            long long s = 0;
            for (int i = 1; i <= n; i += 2)
                for (int j = 1; j <= m; j += 2)
                    s = (s + B[i][j]) % MOD;
            ans = s * s % MOD;
        } else if (nodd && !modd) {
            vector<long long> col(m + 2, 0); // tong cot tren cac hang le
            for (int i = 1; i <= n; i += 2)
                for (int j = 1; j <= m; j++)
                    col[j] = (col[j] + B[i][j]) % MOD;
            long long suf = 0; // tong OL[l] voi l chan > j hien tai
            for (int j = m; j >= 1; j--) {
                if ((j & 1) == 0) suf = (suf + col[j]) % MOD;
                else ans = (ans + col[j] * suf) % MOD;
            }
            ans = ans * 2 % MOD;
        } else if (!nodd && modd) {
            vector<long long> row(n + 2, 0); // tong hang tren cac cot le
            for (int i = 1; i <= n; i++)
                for (int j = 1; j <= m; j += 2)
                    row[i] = (row[i] + B[i][j]) % MOD;
            long long suf = 0;
            for (int i = n; i >= 1; i--) {
                if ((i & 1) == 0) suf = (suf + row[i]) % MOD;
                else ans = (ans + row[i] * suf) % MOD;
            }
            ans = ans * 2 % MOD;
        } else {
            // Suf[i][j] = tong B[k][l] voi k chan >= i, l chan >= j
            vector<vector<long long>> Suf(n + 3, vector<long long>(m + 3, 0));
            for (int i = n; i >= 1; i--)
                for (int j = m; j >= 1; j--) {
                    long long v = ((i & 1) == 0 && (j & 1) == 0) ? B[i][j] : 0;
                    Suf[i][j] = (v + Suf[i+1][j] + Suf[i][j+1] - Suf[i+1][j+1]) % MOD;
                }
            // Q[i][j] = tong B[k][l] voi k chan >= i, l le <= j
            vector<vector<long long>> Q(n + 3, vector<long long>(m + 3, 0));
            for (int i = n; i >= 1; i--)
                for (int j = 1; j <= m; j++) {
                    long long v = ((i & 1) == 0 && (j & 1) == 1) ? B[i][j] : 0;
                    Q[i][j] = (v + Q[i+1][j] + Q[i][j-1] - Q[i+1][j-1]) % MOD;
                }
            long long X = 0, Y = 0;
            for (int i = 1; i <= n; i += 2)
                for (int j = 1; j <= m; j += 2)
                    X = (X + B[i][j] * Suf[i+1][j+1]) % MOD;
            for (int i = 1; i <= n; i += 2)
                for (int j = 2; j <= m; j += 2)
                    Y = (Y + B[i][j] * Q[i+1][j-1]) % MOD;
            ans = 2 * ((X + Y) % MOD) % MOD;
        }

        ans = (ans % MOD + MOD) % MOD;
        cout << ans << '\n';
    }
    return 0;
}
