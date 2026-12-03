#include <array>
#include <iostream>
#include <vector>

using namespace std;

const long long MOD = 1000000007LL;

using Matrix = array<array<long long, 3>, 3>;
using Vector = array<long long, 3>;

Matrix multiply(const Matrix& left, const Matrix& right) {
    Matrix result{};
    for (int i = 0; i < 3; ++i) {
        for (int k = 0; k < 3; ++k) {
            for (int j = 0; j < 3; ++j) {
                result[i][j] = (result[i][j] + left[i][k] * right[k][j]) % MOD;
            }
        }
    }
    return result;
}

Vector apply(const Matrix& matrix, const Vector& vector) {
    Vector result{};
    for (int i = 0; i < 3; ++i) {
        long long total = 0;
        for (int j = 0; j < 3; ++j) {
            total = (total + matrix[i][j] * vector[j]) % MOD;
        }
        result[i] = total;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Length-2 windows forbid "BB" and length-3 windows forbid
    // "BRB", so blue beads sit at least three apart. That spacing
    // already satisfies every longer prime window, hence valid
    // necklaces are counted by f(n) = f(n - 1) + f(n - 3).
    Matrix step = {{{1, 0, 1}, {1, 0, 0}, {0, 1, 0}}};
    vector<Matrix> powers;
    powers.push_back(step);
    for (int k = 1; k < 61; ++k) {
        powers.push_back(multiply(powers[k - 1], powers[k - 1]));
    }

    int test_cases;
    if (!(cin >> test_cases)) {
        return 0;
    }
    while (test_cases--) {
        long long n;
        cin >> n;
        Vector state = {3, 2, 1};  // f(2), f(1), f(0)
        long long exponent = n - 2;
        int bit = 0;
        while (exponent > 0) {
            if (exponent & 1LL) {
                state = apply(powers[bit], state);
            }
            exponent >>= 1LL;
            ++bit;
        }
        cout << state[0] << '\n';
    }
    return 0;
}
