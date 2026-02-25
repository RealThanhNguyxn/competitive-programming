#include <bits/stdc++.h>
using namespace std;

class Solution {
    static constexpr int MAXN = 100000 + 5;

    // Static storage to avoid heap overhead
    alignas(64) inline static int B[MAXN];      // boundary values
    alignas(64) inline static int SL[MAXN], SR[MAXN]; // single-gap [L,-1,R]
    alignas(64) inline static int ML[MAXN], MR[MAXN]; // multi-gap  [L,-1..,R]

    int bCnt, sCnt, mCnt;
    int mn, mx;

    __attribute__((always_inline)) static inline int iabs_fast(int x) {
        int m = x >> 31;
        return (x ^ m) - m;
    }

    __attribute__((always_inline)) static inline int adiff(int a, int b) {
        return iabs_fast(a - b);
    }

    __attribute__((always_inline)) inline bool canFast(int D) const {
        const int x = mn + D;
        const int y = mx - D;
        const int xy = adiff(x, y);

        // boundary blocks
        {
            const int* __restrict b = B;
            int i = 0;
            while (i < bCnt) {
                const int v = b[i++];
                const int dx = adiff(v, x);
                const int dy = adiff(v, y);
                if (__builtin_expect(((dx < dy ? dx : dy) > D), 0)) return false;
            }
        }

        // single-gap blocks: [L, -1, R]
        {
            const int* __restrict l = SL;
            const int* __restrict r = SR;
            int i = 0;
            while (i < sCnt) {
                const int L = l[i];
                const int R = r[i];
                ++i;

                const int Lx = adiff(L, x);
                const int Rx = adiff(R, x);
                const int Ly = adiff(L, y);
                const int Ry = adiff(R, y);

                const int allX = (Lx > Rx ? Lx : Rx);
                const int allY = (Ly > Ry ? Ly : Ry);
                if (__builtin_expect(((allX < allY ? allX : allY) > D), 0)) return false;
            }
        }

        // multi-gap blocks: [L, -1, -1, ..., R]
        {
            const int* __restrict l = ML;
            const int* __restrict r = MR;
            int i = 0;
            while (i < mCnt) {
                const int L = l[i];
                const int R = r[i];
                ++i;

                const int Lx = adiff(L, x);
                const int Rx = adiff(R, x);
                const int Ly = adiff(L, y);
                const int Ry = adiff(R, y);

                const int allX = (Lx > Rx ? Lx : Rx);
                const int allY = (Ly > Ry ? Ly : Ry);

                int xToY = Lx;
                if (xy > xToY) xToY = xy;
                if (Ry > xToY) xToY = Ry;

                int yToX = Ly;
                if (xy > yToX) yToX = xy;
                if (Rx > yToX) yToX = Rx;

                int best = (allX < allY ? allX : allY);
                if (xToY < best) best = xToY;
                if (yToX < best) best = yToX;

                if (__builtin_expect((best > D), 0)) return false;
            }
        }

        return true;
    }

public:
    int minDifference(vector<int>& nums) {
        const int n = (int)nums.size();
        const int* a = nums.data();

        bCnt = sCnt = mCnt = 0;
        mn = INT_MAX;
        mx = INT_MIN;

        int maxFixedGap = 0;

        // Pass 1: fixed gaps + collect values adjacent to -1
        for (int i = 1; i < n; ++i) {
            const int u = a[i - 1];
            const int v = a[i];

            if (u != -1 && v != -1) {
                const int d = adiff(u, v);
                if (d > maxFixedGap) maxFixedGap = d;
            } else if ((u == -1) ^ (v == -1)) {
                const int w = (u == -1 ? v : u);
                if (w < mn) mn = w;
                if (w > mx) mx = w;
            }
        }

        // all -1
        if (mn == INT_MAX) return maxFixedGap;

        // Pass 2: build compressed constraints
        int i = 0;
        while (i < n) {
            if (a[i] != -1) { ++i; continue; }

            int j = i + 1;
            while (j < n && a[j] == -1) ++j;

            const bool hasL = (i > 0 && a[i - 1] != -1);
            const bool hasR = (j < n && a[j] != -1);

            if (hasL && hasR) {
                const int L = a[i - 1];
                const int R = a[j];
                if (j == i + 1) {
                    SL[sCnt] = L;
                    SR[sCnt] = R;
                    ++sCnt;
                } else {
                    ML[mCnt] = L;
                    MR[mCnt] = R;
                    ++mCnt;
                }
            } else if (hasL) {
                B[bCnt++] = a[i - 1];
            } else if (hasR) {
                B[bCnt++] = a[j];
            }

            i = j;
        }

        int lo = maxFixedGap;
        int hi = (mx - mn + 1) >> 1;
        if (hi < lo) hi = lo;

        // Standard lower_bound on answer
        while (lo < hi) {
            const int mid = lo + ((hi - lo) >> 1);
            if (canFast(mid)) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};
