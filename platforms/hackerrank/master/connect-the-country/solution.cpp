#include <bits/stdc++.h>
using namespace std;
using ld = long double;

ld logC(int a, int b) {
    if (b < 0 || b > a) return -1e300L;
    return lgammal((ld)a + 1.0L) - lgammal((ld)b + 1.0L) - lgammal((ld)(a - b) + 1.0L);
}

int solve(int n) {
    if (n <= 1) return 0;
    vector<int> M(n + 1);
    for (int k = 0; k <= n; k++) M[k] = k * (k - 1) / 2;
    vector<vector<ld>> Cnk(n + 1, vector<ld>(n + 1, 0.0L));
    for (int i = 0; i <= n; i++) {
        Cnk[i][0] = Cnk[i][i] = 1.0L;
        for (int j = 1; j < i; j++) Cnk[i][j] = Cnk[i - 1][j - 1] + Cnk[i - 1][j];
    }
    vector<vector<ld>> p(n + 1);
    p[1] = vector<ld>(1, 1.0L);
    for (int k = 2; k <= n; k++) {
        p[k].assign(M[k] + 1, 0.0L);
        for (int m = 0; m <= M[k]; m++) {
            ld disc = 0.0L;
            for (int s = 1; s < k; s++) {
                int rest = k - s;
                int jlo = max(0, m - M[rest]);
                int jhi = min(M[s], m);
                if (jlo > jhi) continue;
                ld w = expl(logC(M[s], jlo) + logC(M[rest], m - jlo) - logC(M[k], m));
                ld inner = 0.0L;
                for (int j = jlo; j <= jhi; j++) {
                    inner += p[s][j] * w;
                    if (j < jhi) {
                        w *= (ld)(M[s] - j) * (ld)(m - j) / ((ld)(j + 1) * (ld)(M[rest] - m + j + 1));
                    }
                }
                disc += Cnk[k - 1][s - 1] * inner;
            }
            ld val = 1.0L - disc;
            if (val < 0.0L) val = 0.0L;
            if (val > 1.0L) val = 1.0L;
            p[k][m] = val;
        }
    }
    ld E = 0.0L;
    for (int m = 0; m < M[n]; m++) E += 1.0L - p[n][m];
    return (int)floorl(E + 1e-12L);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    int result = solve(n);
    const char* path = getenv("OUTPUT_PATH");
    if (path) {
        ofstream fout(path);
        fout << result << "\n";
    } else {
        cout << result << "\n";
    }
    return 0;
}
