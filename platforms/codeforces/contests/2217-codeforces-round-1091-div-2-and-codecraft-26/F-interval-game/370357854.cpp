#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

static inline int64 count_disjoint(int limit, int mask) {
    if (limit < 0) return 0;

    int64 tight = 1, loose = 0;

    for (int bit = 30; bit >= 0; --bit) {
        int limBit = (limit >> bit) & 1;
        int maskBit = (mask >> bit) & 1;

        int64 newTight = 0, newLoose = 0;

        // From already-loose states:
        // choose 0 always; choose 1 only if mask has 0 here
        newLoose += loose;              // choose 0
        if (maskBit == 0) newLoose += loose; // choose 1

        // From tight states:
        if (limBit == 0) {
            // must choose 0
            newTight += tight;
        } else {
            // choose 0 -> becomes loose
            newLoose += tight;
            // choose 1 -> stays tight, only if allowed by mask
            if (maskBit == 0) newTight += tight;
        }

        tight = newTight;
        loose = newLoose;
    }

    return tight + loose;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int x1, x2;
        cin >> x1 >> x2;

        int bestX = 0;
        int64 bestCnt = (1LL << 62);

        for (int X = 0; X < x1; ++X) {
            int limit = (x2 - 1 - X) / 2;
            int64 ways = 0;

            if (x2 - 1 - X >= 0) {
                int64 kCount = count_disjoint(limit, X);
                ways = kCount * (1LL << __builtin_popcount((unsigned)X));
            }

            if (ways < bestCnt) {
                bestCnt = ways;
                bestX = X;
            }
        }

        // Realize xor = bestX by taking l1 = 1, r1 = x1 - bestX
        cout << 1 << ' ' << (x1 - bestX) << '\n';
    }
    return 0;
}