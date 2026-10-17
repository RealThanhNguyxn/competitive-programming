#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<int> X(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> X[i];
    }

    // J la chi so dau tien sao cho 2^J - 1 > K.
    int J = 1;
    while ((1LL << J) - 1 <= K) {
        ++J;
    }

    // prev[j][k] = he so bac k cua F_{i-1,j}(z).
    vector<vector<int>> prev(
        J + 1, vector<int>(K + 1, 0)
    );

    vector<vector<int>> cur(
        J + 1, vector<int>(K + 1, 0)
    );

    // F_{0,j}(z) = 1.
    for (int j = 1; j <= J; ++j) {
        prev[j][0] = 1;
    }

    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= J; ++j) {
            long long w = (1LL << j) - 1;

            // Neu w > K, cac so hang bac cao hon K
            // khong anh huong den cac he so can tinh.
            if (w > K) {
                cur[j] = prev[1];
                continue;
            }

            long long shift = w * (X[i] + 1LL);

            for (int k = 0; k <= K; ++k) {
                int val = prev[1][k];

                // Tru z^shift * F_{i-1,j+1}(z).
                if (k >= shift) {
                    val -= prev[j + 1][k - shift];
                    if (val < 0) {
                        val += MOD;
                    }
                }

                // Chia cho (1 - z^w):
                // cur[j][k] = numerator[k] + cur[j][k-w].
                if (k >= w) {
                    val += cur[j][k - w];
                    if (val >= MOD) {
                        val -= MOD;
                    }
                }

                cur[j][k] = val;
            }
        }

        prev.swap(cur);
    }

    // F_{N,1}(z) chua dap an.
    for (int k = 1; k <= K; ++k) {
        if (k > 1) cout << ' ';
        cout << prev[1][k];
    }
    cout << '\n';

    return 0;
}
