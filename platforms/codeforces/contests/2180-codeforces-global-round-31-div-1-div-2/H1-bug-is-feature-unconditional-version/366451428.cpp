#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

static inline int64 lg2ll(uint64_t x) {
    return 63 - __builtin_clzll(x);
}

struct Node {
    int mask;
    Node(int m = 0) : mask(m) {}
    Node(bool z, bool o, bool t) {
        mask = (int)z | ((int)o << 1) | ((int)t << 2);
    }
    bool has(int i) const { return (mask >> i) & 1; }

    Node mex1() const {
        return Node(has(1) ^ has(2), has(0), false);
    }

    Node mex2() const {
        return Node(false, has(2), has(0) ^ has(1));
    }

    Node operator^(const Node& other) const { return Node(mask ^ other.mask); }
    Node& operator^=(const Node& other) {
        mask ^= other.mask;
        return *this;
    }

    int nim() const { return mask >> 1; }
};

const Node ZERO_NODE(0);
const Node FULL_PERIOD(true, true, false);
const Node FULL_PERIOD_MEX = FULL_PERIOD.mex1();
const Node G0(true, false, false);
const Node G1(false, true, false);

static inline int64 period(int64 k) { return 1LL << (k + 1); }
static inline int64 halfPeriod(int64 k) { return 1LL << k; }
static inline int64 remInPeriod(int64 x, int64 k) { return x & (period(k) - 1); }
static inline bool oddPeriodCount(int64 x, int64 k) { return (x >> (k + 1)) & 1LL; }

Node grundyOne(int64 q, int64 k) {
    if (k == 0) return (q & 1) ? G1 : G0;

    if (remInPeriod(q, k) < halfPeriod(k)) {
        return grundyOne(q, k - 1).mex1();
    } else {
        return grundyOne(q, k - 1).mex2();
    }
}

Node prefixXor(int64 r, int64 k) {
    Node periodEffect = oddPeriodCount(r, k) ? FULL_PERIOD : ZERO_NODE;
    r = remInPeriod(r, k);

    if (k == 0) {
        return ((r == 0) ? G0 : FULL_PERIOD) ^ periodEffect;
    }

    if (r < halfPeriod(k)) {
        return prefixXor(r, k - 1).mex1() ^ periodEffect;
    } else {
        return prefixXor(r - halfPeriod(k), k - 1).mex2()
             ^ FULL_PERIOD_MEX ^ periodEffect;
    }
}

Node rangeXor(int64 l, int64 r, int64 k) {
    if (l > r) return ZERO_NODE;
    return (l ? prefixXor(l - 1, k) : ZERO_NODE) ^ prefixXor(r, k);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        Node ans(0);

        for (int i = 0; i < n; ++i) {
            int64 a, b, c, l, r;
            cin >> a >> b >> c >> l >> r;

            int64 diff = b - a;
            int64 tL = l - c;
            int64 tR = r - c;

            int64 k = lg2ll((uint64_t)(diff & -diff));
            int64 D = diff >> k;

            if (tL / D == tR / D) {
                if (((tR - tL + 1) & 1LL) != 0) {
                    ans ^= grundyOne(tL / D, k);
                }
                continue;
            }

            int64 firstFull = (tL + D - 1) / D;
            int64 afterFull = tR / D;

            if (firstFull < afterFull) {
                ans ^= rangeXor(firstFull, afterFull - 1, k);
            }

            if (((firstFull * D - tL) & 1LL) != 0) {
                ans ^= grundyOne(tL / D, k);
            }

            if (((tR - afterFull * D + 1) & 1LL) != 0) {
                ans ^= grundyOne(tR / D, k);
            }
        }

        cout << (ans.nim() ? "Bug" : "Feature") << '\n';
    }

    return 0;
}