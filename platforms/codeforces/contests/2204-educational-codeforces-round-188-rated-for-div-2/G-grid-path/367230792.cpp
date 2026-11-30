#include <bits/stdc++.h>
using namespace std;

using Matrix = vector<vector<int>>;

int MOD, K;

inline int addmod(int a, int b) {
    a += b;
    if (a >= MOD) a -= MOD;
    if (a < 0) a += MOD;
    return a;
}

Matrix multiply(const Matrix& A, const Matrix& B) {
    Matrix BT(K, vector<int>(K));
    for (int i = 0; i < K; ++i)
        for (int j = 0; j < K; ++j)
            BT[i][j] = B[j][i];

    Matrix C(K, vector<int>(K, 0));
    for (int i = 0; i < K; ++i) {
        for (int j = 0; j < K; ++j) {
            unsigned long long s = 0;
            for (int z = 0; z < K; ++z) {
                s += 1ULL * A[i][z] * BT[j][z];
                if ((z & 15) == 15) s %= MOD;
            }
            C[i][j] = (int)(s % MOD);
        }
    }
    return C;
}

Matrix mpow(Matrix base, long long exp) {
    Matrix res(K, vector<int>(K, 0));
    for (int i = 0; i < K; ++i) res[i][i] = 1;

    while (exp > 0) {
        if (exp & 1) res = multiply(res, base);
        base = multiply(base, base);
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    int m;
    cin >> n >> m >> MOD;

    if (n == 1) {
        cout << (m % MOD) << '\n';
        return 0;
    }

    K = 2 * m + 1;
    Matrix T(K, vector<int>(K, 0));

    // State:
    // [A[0..m-1], B[0..m-1], ans]

    // A'[l] = - sum_{p<l} (l-p) A[p] - sum_{q<l} (q+1) B[q]
    for (int l = 0; l < m; ++l) {
        for (int p = 0; p < l; ++p) {
            T[l][p] = addmod(T[l][p], MOD - (l - p) % MOD);
        }
        for (int q = 0; q < l; ++q) {
            T[l][m + q] = addmod(T[l][m + q], MOD - (q + 1) % MOD);
        }
    }

    // B'[r] = sum_{p<=r} (m-p) A[p] + sum_q min(q+1, r+1) B[q]
    for (int r = 0; r < m; ++r) {
        int row = m + r;
        for (int p = 0; p <= r; ++p) {
            T[row][p] = addmod(T[row][p], (m - p) % MOD);
        }
        for (int q = 0; q < m; ++q) {
            T[row][m + q] = addmod(T[row][m + q], min(q + 1, r + 1) % MOD);
        }
    }

    // ans' = ans + sum_l (m-l) * A'[l] + sum_r (r+1) * B'[r]
    T[K - 1][K - 1] = 1;
    for (int l = 0; l < m; ++l) {
        int w = (m - l) % MOD;
        for (int j = 0; j < K; ++j) {
            T[K - 1][j] = (T[K - 1][j] + 1LL * w * T[l][j]) % MOD;
        }
    }
    for (int r = 0; r < m; ++r) {
        int w = (r + 1) % MOD;
        int row = m + r;
        for (int j = 0; j < K; ++j) {
            T[K - 1][j] = (T[K - 1][j] + 1LL * w * T[row][j]) % MOD;
        }
    }

    Matrix P = mpow(T, n - 1);

    // Base layer t = 1:
    // F_1(l, r) = 1 if l == 0 else 0
    // so A[0] = 1, others 0, B[*] = 0
    // ans after 1 row = number of intervals [0, r] = m
    vector<int> init(K, 0);
    init[0] = 1;
    init[K - 1] = m % MOD;

    long long answer = 0;
    for (int j = 0; j < K; ++j) {
        answer = (answer + 1LL * P[K - 1][j] * init[j]) % MOD;
    }

    cout << answer % MOD << '\n';
    return 0;
}