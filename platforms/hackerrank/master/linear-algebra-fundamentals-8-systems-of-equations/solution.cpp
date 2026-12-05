#include <bits/stdc++.h>
using namespace std;

long long llgcd(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

struct Frac {
    long long n, d; // d > 0
    Frac(long long n_ = 0, long long d_ = 1) {
        if (d_ < 0) { n_ = -n_; d_ = -d_; }
        long long g = llgcd(n_, d_);
        if (g > 0) { n_ /= g; d_ /= g; }
        n = n_; d = d_;
    }
    Frac operator+(const Frac& o) const { return Frac(n * o.d + o.n * d, d * o.d); }
    Frac operator-(const Frac& o) const { return Frac(n * o.d - o.n * d, d * o.d); }
    Frac operator*(const Frac& o) const { return Frac(n * o.n, d * o.d); }
    Frac operator/(const Frac& o) const { return Frac(n * o.d, d * o.n); }
    bool isZero() const { return n == 0; }
};

// rank of a matrix given as rows of Frac
int rankOf(vector<vector<Frac>> m) {
    int rows = (int)m.size(), cols = (int)m[0].size(), r = 0;
    for (int c = 0; c < cols && r < rows; c++) {
        int piv = -1;
        for (int i = r; i < rows; i++) if (!m[i][c].isZero()) { piv = i; break; }
        if (piv < 0) continue;
        swap(m[piv], m[r]);
        for (int i = 0; i < rows; i++) {
            if (i != r && !m[i][c].isZero()) {
                Frac f = m[i][c] / m[r][c];
                for (int j = c; j < cols; j++) m[i][j] = m[i][j] - f * m[r][j];
            }
        }
        r++;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // System: a x + y + 2 z = 0 ; x + 2 y + z = b ; 2 x + y + a z = 0
    // b is a nonzero constant; consistency of M x = b*e2 is equivalent to b = 1.
    for (long long a = -100; a <= 100; a++) {
        vector<vector<Frac>> M = {
            {Frac(a), Frac(1), Frac(2)},
            {Frac(1), Frac(2), Frac(1)},
            {Frac(2), Frac(1), Frac(a)}
        };
        vector<vector<Frac>> Aug = {
            {Frac(a), Frac(1), Frac(2), Frac(0)},
            {Frac(1), Frac(2), Frac(1), Frac(1)},
            {Frac(2), Frac(1), Frac(a), Frac(0)}
        };
        if (rankOf(Aug) > rankOf(M)) {
            cout << a << "\n";
            return 0;
        }
    }
    return 0;
}
