#include <iostream>
#include <vector>

using namespace std;

const long long MOD = 1000000007LL;

using Matrix = vector<vector<long long>>;

Matrix identity_matrix(int size) {
    Matrix result(size, vector<long long>(size, 0));
    for (int i = 0; i < size; ++i) {
        result[i][i] = 1;
    }
    return result;
}

Matrix multiply(const Matrix& left, const Matrix& right) {
    int size = static_cast<int>(left.size());
    Matrix result(size, vector<long long>(size, 0));
    for (int i = 0; i < size; ++i) {
        for (int k = 0; k < size; ++k) {
            if (left[i][k] == 0) {
                continue;
            }
            for (int j = 0; j < size; ++j) {
                result[i][j] = (result[i][j] + left[i][k] * right[k][j]) % MOD;
            }
        }
    }
    return result;
}

Matrix matrix_power(Matrix base, long long exponent) {
    Matrix result = identity_matrix(static_cast<int>(base.size()));
    while (exponent > 0) {
        if (exponent & 1LL) {
            result = multiply(result, base);
        }
        base = multiply(base, base);
        exponent >>= 1LL;
    }
    return result;
}

// Left-multiplying by the round where child `child` plays only
// changes that child's row: it gains both neighbours' rows.
void apply_round(Matrix& transform, int child) {
    int size = static_cast<int>(transform.size());
    int left = (child - 1 + size) % size;
    int right = (child + 1) % size;
    for (int col = 0; col < size; ++col) {
        transform[child][col] =
            (transform[child][col] + transform[left][col] + transform[right][col]) % MOD;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) {
        return 0;
    }
    for (int tc = 0; tc < test_cases; ++tc) {
        int n;
        long long rounds;
        cin >> n >> rounds;
        vector<long long> values(n);
        for (int i = 0; i < n; ++i) {
            cin >> values[i];
            values[i] %= MOD;
        }

        // One full cycle starting at child 0, raised to the number
        // of whole cycles, then the remaining partial rounds.
        Matrix cycle = identity_matrix(n);
        for (int child = 0; child < n; ++child) {
            apply_round(cycle, child);
        }
        Matrix transform = matrix_power(cycle, rounds / n);
        for (long long child = 0; child < rounds % n; ++child) {
            apply_round(transform, static_cast<int>(child));
        }

        // Starting at child s is the start-at-0 game on the array
        // rotated so that s comes first, rotated back afterwards.
        for (int start = 0; start < n; ++start) {
            for (int child = 0; child < n; ++child) {
                int offset = (child - start + n) % n;
                long long total = 0;
                for (int e = 0; e < n; ++e) {
                    total = (total + transform[offset][e] * values[(start + e) % n]) % MOD;
                }
                if (child) {
                    cout << ' ';
                }
                cout << total;
            }
            cout << '\n';
        }
        if (tc + 1 < test_cases) {
            cout << '\n';
        }
    }
    return 0;
}
