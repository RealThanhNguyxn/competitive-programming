#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Build implicit mid-BST: for each index t, store its subtree interval [L[t], R[t]]
    vector<int> L(n + 1), R(n + 1);
    vector<int> stL, stR;
    stL.reserve(64);
    stR.reserve(64);
    stL.push_back(1);
    stR.push_back(n);

    while (!stL.empty()) {
        int l = stL.back(); stL.pop_back();
        int r = stR.back(); stR.pop_back();
        int m = (l + r) >> 1;
        L[m] = l;
        R[m] = r;
        if (l <= m - 1) {
            stL.push_back(l);
            stR.push_back(m - 1);
        }
        if (m + 1 <= r) {
            stL.push_back(m + 1);
            stR.push_back(r);
        }
    }

    // p[k] = number of pairs (i,j) with beauty = k
    vector<long long> p(n + 1, 0);

    // For ancestor-case counting by distance d = j - i:
    // Each node i contributes distances 1..(R[i]-i) for pairs (i, i+d) where i ancestor.
    // Each node j contributes distances 1..(j-L[j]) for pairs (j-d, j) where j ancestor.
    vector<int> diff(n + 3, 0);

    // Bucketing by R and by L (counting sort)
    vector<int> cntR(n + 2, 0), cntL(n + 2, 0);

    // Collect distinct a = (R[i]-i) and b = (i-L[i]) values (they are few)
    vector<unsigned char> markA(n + 1, 0), markB(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        int a = R[i] - i;     // right extension
        int b = i - L[i];     // left extension
        markA[a] = 1;
        markB[b] = 1;

        cntR[R[i]]++;
        cntL[L[i]]++;

        if (a > 0) { diff[1]++; diff[a + 1]--; }
        if (b > 0) { diff[1]++; diff[b + 1]--; }
    }

    vector<int> valsA, valsB;
    valsA.reserve(64);
    valsB.reserve(64);
    for (int v = 0; v <= n; ++v) if (markA[v]) valsA.push_back(v);
    for (int v = 0; v <= n; ++v) if (markB[v]) valsB.push_back(v);

    vector<int> idA(n + 1, -1), idB(n + 1, -1);
    for (int i = 0; i < (int)valsA.size(); ++i) idA[valsA[i]] = i;
    for (int i = 0; i < (int)valsB.size(); ++i) idB[valsB[i]] = i;

    // Ancestor contribution -> beauty = n - d
    long long cur = 0;
    for (int d = 1; d <= n - 1; ++d) {
        cur += diff[d];
        p[n - d] += cur;
    }

    // Counting sort indices by R and by L
    vector<int> posR(n + 2, 0), posL(n + 2, 0);
    for (int v = 1; v <= n; ++v) {
        posR[v + 1] = posR[v] + cntR[v];
        posL[v + 1] = posL[v] + cntL[v];
    }
    vector<int> curR = posR, curL = posL;
    vector<int> ordR(n), ordL(n);

    for (int i = 1; i <= n; ++i) {
        ordR[curR[R[i]]++] = i;
        ordL[curL[L[i]]++] = i;
    }

    // Precompute k = n-2-(a+b) for all (aId, bId) to save ops
    const int MA = (int)valsA.size();
    const int MB = (int)valsB.size();
    vector<vector<int>> kMat(MB, vector<int>(MA));
    for (int bi = 0; bi < MB; ++bi) {
        for (int ai = 0; ai < MA; ++ai) {
            kMat[bi][ai] = n - 2 - (valsA[ai] + valsB[bi]);
        }
    }

    // Non-ancestor sweep over Lval:
    // active i are those with R[i] < Lval  <=> R[i] <= Lval-1
    vector<long long> freqA(MA, 0);
    vector<long long> cntBucketB(MB, 0);
    vector<int> usedB;
    usedB.reserve(MB);

    for (int Lval = 1; Lval <= n; ++Lval) {
        int rv = Lval - 1;
        if (rv >= 1) {
            for (int t = posR[rv]; t < posR[rv + 1]; ++t) {
                int i = ordR[t];
                int a = R[i] - i;
                freqA[idA[a]]++;
            }
        }

        usedB.clear();
        for (int t = posL[Lval]; t < posL[Lval + 1]; ++t) {
            int j = ordL[t];
            int b = j - Lval;
            int bid = idB[b];
            if (cntBucketB[bid] == 0) usedB.push_back(bid);
            cntBucketB[bid]++;
        }

        for (int bid : usedB) {
            long long cntBv = cntBucketB[bid];
            const auto &row = kMat[bid];
            for (int ai = 0; ai < MA; ++ai) {
                long long fa = freqA[ai];
                if (!fa) continue;
                int k = row[ai];
                if (k >= 0 && k <= n) p[k] += fa * cntBv;
            }
            cntBucketB[bid] = 0;
        }
    }

    // Output p_0..p_n
    for (int k = 0; k <= n; ++k) {
        if (k) cout << ' ';
        cout << p[k];
    }
    cout << '\n';
    return 0;
}