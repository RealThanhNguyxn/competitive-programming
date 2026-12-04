#include <bits/stdc++.h>
using namespace std;
using ld = long double;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ld p[7];
    for (int i = 1; i <= 6; i++) {
        if (!(cin >> p[i])) return 0;
    }
    long long N;
    cin >> N;

    ld T[7][7];
    for (int i = 1; i <= 6; i++)
        for (int j = 1; j <= 6; j++)
            T[i][j] = (i == j) ? 0.0L : p[j] / (1.0L - p[i]);

    ld v[7], A[7], B[7];
    ld mu1 = 0.0L;
    for (int s = 1; s <= 6; s++) {
        v[s] = p[s];
        mu1 += (ld)s * p[s];
    }
    for (int s = 1; s <= 6; s++) {
        ld d = (ld)s - mu1;
        A[s] = d * v[s];
        B[s] = d * d * v[s];
    }
    ld mean = mu1;

    for (long long step = 2; step <= N; step++) {
        ld nv[7] = {0};
        for (int j = 1; j <= 6; j++)
            for (int i = 1; i <= 6; i++)
                nv[j] += v[i] * T[i][j];
        ld mu = 0.0L;
        for (int j = 1; j <= 6; j++) mu += (ld)j * nv[j];
        ld nA[7] = {0}, nB[7] = {0};
        for (int j = 1; j <= 6; j++) {
            ld delta = (ld)j - mu;
            for (int i = 1; i <= 6; i++) {
                ld w = T[i][j];
                if (w == 0.0L) continue;
                nA[j] += w * (A[i] + delta * v[i]);
                nB[j] += w * (B[i] + 2.0L * delta * A[i] + delta * delta * v[i]);
            }
        }
        for (int s = 1; s <= 6; s++) {
            v[s] = nv[s];
            A[s] = nA[s];
            B[s] = nB[s];
        }
        mean += mu;
    }

    ld var = 0.0L;
    for (int s = 1; s <= 6; s++) var += B[s];

    cout << fixed << setprecision(12) << (double)mean << "\n" << (double)var << "\n";
    return 0;
}
