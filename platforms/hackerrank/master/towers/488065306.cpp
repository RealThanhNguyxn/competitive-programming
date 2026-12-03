#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

using Matrix = vector<vector<long long>>;

Matrix multiply(const Matrix &a, const Matrix &b) {
    int n = (int)a.size();
    Matrix c(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (a[i][k] == 0) continue;
            for (int j = 0; j < n; ++j) {
                c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
            }
        }
    }
    return c;
}

Matrix matrix_power(Matrix base, long long exp) {
    int n = (int)base.size();
    Matrix result(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) result[i][i] = 1;
    while (exp > 0) {
        if (exp & 1) result = multiply(result, base);
        base = multiply(base, base);
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    int K;
    if (!(cin >> N)) return 0;
    cin >> K;
    vector<int> heights(K);
    int max_height = 0;
    for (int i = 0; i < K; ++i) {
        cin >> heights[i];
        max_height = max(max_height, heights[i]);
    }

    // f(n) = number of towers of height n; f(n) = sum_{h in heights} f(n - h).
    int order = max_height;
    vector<long long> f(order, 0);
    f[0] = 1;
    for (int n = 1; n < order; ++n) {
        long long total = 0;
        for (int h : heights) {
            if (h <= n) total = (total + f[n - h]) % MOD;
        }
        f[n] = total;
    }

    long long towers;
    if (N < order) {
        towers = f[N];
    } else {
        Matrix transition(order, vector<long long>(order, 0));
        for (int h : heights) transition[0][h - 1] = 1;
        for (int i = 1; i < order; ++i) transition[i][i - 1] = 1;
        Matrix power = matrix_power(transition, N - (order - 1));
        towers = 0;
        for (int j = 0; j < order; ++j) {
            towers = (towers + power[0][j] * f[order - 1 - j]) % MOD;
        }
    }

    cout << (2 * towers) % MOD << '\n';
    return 0;
}
