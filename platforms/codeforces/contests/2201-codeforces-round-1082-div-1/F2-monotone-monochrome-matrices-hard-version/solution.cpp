#include <bits/stdc++.h>
using namespace std;

static inline uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    const uint64_t SEED_C1 = 0x1234567890abcdefULL;
    const uint64_t SEED_C2 = 0xfedcba0987654321ULL;
    const uint64_t SEED_R1 = 0x3141592653589793ULL;
    const uint64_t SEED_R2 = 0x2718281828459045ULL;

    const int MAXN = 2000000 + 5;

    // Current degree/hash for each row/col vertex (1..n)
    vector<int> rowDeg(MAXN), colDeg(MAXN);
    vector<uint64_t> rowH1(MAXN), rowH2(MAXN), colH1(MAXN), colH2(MAXN);

    // Degree buckets (indexed by degree 0..n)
    vector<int> cntRowDeg(MAXN), cntColDeg(MAXN);

    // Row degree-bucket moments for twin-check
    vector<uint64_t> rSum1(MAXN), rSum2(MAXN), rSq1(MAXN), rSq2(MAXN);

    // Col degree-bucket moments for twin-check
    vector<uint64_t> cSum1(MAXN), cSum2(MAXN), cSq1(MAXN), cSq2(MAXN);

    // Conjugate check:
    // A[k] = #rows with degree > k, for k in [0..n-1]
    // cntAVal[x] = #k such that A[k] = x
    vector<int> A(MAXN), cntAVal(MAXN);

    auto mul64 = [&](uint64_t a, uint64_t b) -> uint64_t {
        return (uint64_t)((__uint128_t)a * b); // mod 2^64
    };

    string out;
    out.reserve(1 << 24);

    while (T--) {
        int n, q;
        cin >> n >> q;

        // Reset only used prefix [0..n]
        for (int i = 1; i <= n; ++i) {
            rowDeg[i] = colDeg[i] = 0;
            rowH1[i] = rowH2[i] = 0;
            colH1[i] = colH2[i] = 0;
        }
        for (int d = 0; d <= n; ++d) {
            cntRowDeg[d] = cntColDeg[d] = 0;

            rSum1[d] = rSum2[d] = rSq1[d] = rSq2[d] = 0;
            cSum1[d] = cSum2[d] = cSq1[d] = cSq2[d] = 0;

            cntAVal[d] = 0;
            if (d < n) A[d] = 0;
        }

        // Initially all rows/cols degree 0
        cntRowDeg[0] = n;
        cntColDeg[0] = n;

        // Initially A[k] = 0 for all k in [0..n-1]
        cntAVal[0] = n;

        int badRow = 0, badCol = 0, badConj = 0;

        auto isBadRowBucket = [&](int d) -> bool {
            int c = cntRowDeg[d];
            if (c <= 1) return false;
            if (mul64((uint64_t)c, rSq1[d]) != mul64(rSum1[d], rSum1[d])) return true;
            if (mul64((uint64_t)c, rSq2[d]) != mul64(rSum2[d], rSum2[d])) return true;
            return false;
        };

        auto isBadColBucket = [&](int d) -> bool {
            int c = cntColDeg[d];
            if (c <= 1) return false;
            if (mul64((uint64_t)c, cSq1[d]) != mul64(cSum1[d], cSum1[d])) return true;
            if (mul64((uint64_t)c, cSq2[d]) != mul64(cSum2[d], cSum2[d])) return true;
            return false;
        };

        auto badConjAt = [&](int x) -> bool {
            return cntColDeg[x] != cntAVal[x];
        };

        auto decConj = [&](int x) {
            if (0 <= x && x <= n) badConj -= (int)badConjAt(x);
        };
        auto incConj = [&](int x) {
            if (0 <= x && x <= n) badConj += (int)badConjAt(x);
        };

        auto applyRowBucket = [&](int d, uint64_t h1, uint64_t h2, int sign) {
            bool before = isBadRowBucket(d);

            if (sign == -1) {
                cntRowDeg[d]--;
                rSum1[d] -= h1;
                rSum2[d] -= h2;
                rSq1[d] -= mul64(h1, h1);
                rSq2[d] -= mul64(h2, h2);
            } else {
                cntRowDeg[d]++;
                rSum1[d] += h1;
                rSum2[d] += h2;
                rSq1[d] += mul64(h1, h1);
                rSq2[d] += mul64(h2, h2);
            }

            bool after = isBadRowBucket(d);
            badRow += (int)after - (int)before;
        };

        auto applyColBucket = [&](int d, uint64_t h1, uint64_t h2, int sign) {
            bool before = isBadColBucket(d);

            if (sign == -1) {
                cntColDeg[d]--;
                cSum1[d] -= h1;
                cSum2[d] -= h2;
                cSq1[d] -= mul64(h1, h1);
                cSq2[d] -= mul64(h2, h2);
            } else {
                cntColDeg[d]++;
                cSum1[d] += h1;
                cSum2[d] += h2;
                cSq1[d] += mul64(h1, h1);
                cSq2[d] += mul64(h2, h2);
            }

            bool after = isBadColBucket(d);
            badCol += (int)after - (int)before;
        };

        for (int qi = 0; qi < q; ++qi) {
            int r, c;
            cin >> r >> c;

            // ---- Row update: degree d -> d+1 ----
            int d = rowDeg[r];

            // Remove old row from bucket d
            applyRowBucket(d, rowH1[r], rowH2[r], -1);

            // Update A[d]++
            int oldA = A[d];
            decConj(oldA);
            decConj(oldA + 1);

            cntAVal[oldA]--;
            A[d] = oldA + 1;
            cntAVal[oldA + 1]++;

            incConj(oldA);
            incConj(oldA + 1);

            // Update row hash by adding column c
            uint64_t wc1 = splitmix64((uint64_t)c ^ SEED_C1);
            uint64_t wc2 = splitmix64((uint64_t)c ^ SEED_C2);
            rowH1[r] += wc1;
            rowH2[r] += wc2;

            rowDeg[r] = d + 1;

            // Add new row to bucket d+1
            applyRowBucket(d + 1, rowH1[r], rowH2[r], +1);

            // ---- Column update: degree dc -> dc+1 ----
            int dc = colDeg[c];

            // Conjugate mismatch touches degrees dc and dc+1 (because cntColDeg changes there)
            decConj(dc);
            decConj(dc + 1);

            // Remove old column from bucket dc
            applyColBucket(dc, colH1[c], colH2[c], -1);

            // Update column hash by adding row r
            uint64_t wr1 = splitmix64((uint64_t)r ^ SEED_R1);
            uint64_t wr2 = splitmix64((uint64_t)r ^ SEED_R2);
            colH1[c] += wr1;
            colH2[c] += wr2;

            colDeg[c] = dc + 1;

            // Add new column to bucket dc+1
            applyColBucket(dc + 1, colH1[c], colH2[c], +1);

            incConj(dc);
            incConj(dc + 1);

            out += (badRow == 0 && badCol == 0 && badConj == 0) ? "YES\n" : "NO\n";
        }
    }

    cout << out;
    return 0;
}