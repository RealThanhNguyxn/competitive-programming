#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 5005;
static unsigned char dp1[MAXN][MAXN];
static unsigned char dp2[MAXN][MAXN];

static inline unsigned char base_cell(int i, int j, int n) {
    // Coordinates are handled in the same orientation as the accepted construction.
    // This is the "almost valid" pattern from the editorial.
    return (i + j <= n - 1) && ((i - j) % 3 != 0);
}

void solve_one(int n) {
    for (int i = 0; i < n; ++i) {
        memset(dp1[i], 0, n * sizeof(dp1[i][0]));
        memset(dp2[i], 0, n * sizeof(dp2[i][0]));
    }

    // Mark the secondary-diagonal cells where the base pattern is bad,
    // and start one Pascal-style correction from each of them.
    for (int i = 0; i < n; ++i) {
        int j = n - 1 - i;
        if (base_cell(i, j, n)) continue;

        if (i < n / 2) {
            if (i > 0) dp1[i - 1][j] ^= 1;
        } else {
            if (j > 0) dp2[i][j - 1] ^= 1;
        }
    }

    // Propagate the first family of Pascal corrections upward.
    for (int i = n - 1; i >= 1; --i) {
        for (int j = 0; j < n; ++j) {
            if (!dp1[i][j]) continue;
            dp1[i - 1][j] ^= 1;
            if (j + 1 < n) dp1[i - 1][j + 1] ^= 1;
        }
    }

    // Propagate the second family of Pascal corrections leftward.
    for (int j = n - 1; j >= 1; --j) {
        for (int i = 0; i < n; ++i) {
            if (!dp2[i][j]) continue;
            dp2[i][j - 1] ^= 1;
            if (i + 1 < n) dp2[i + 1][j - 1] ^= 1;
        }
    }

    // Output in the original top-left to bottom-right order.
    for (int i = n - 1; i >= 0; --i) {
        for (int j = n - 1; j >= 0; --j) {
            unsigned char val = base_cell(i, j, n);

            // Flip the bad secondary-diagonal cells themselves.
            if (i + j == n - 1 && !val) val = 1;

            // Add all Pascal corrections.
            val ^= dp1[i][j] ^ dp2[i][j];

            cout << int(val) << (j ? ' ' : '\n');
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        solve_one(n);
    }
    return 0;
}