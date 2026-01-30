#include <bits/stdc++.h>
using namespace std;

struct Mat {
    int a00, a01, a10, a11;
};

int MODR;

static Mat mul(const Mat& A, const Mat& B) {
    long long x00 = 1LL * A.a00 * B.a00 + 1LL * A.a01 * B.a10;
    long long x01 = 1LL * A.a00 * B.a01 + 1LL * A.a01 * B.a11;
    long long x10 = 1LL * A.a10 * B.a00 + 1LL * A.a11 * B.a10;
    long long x11 = 1LL * A.a10 * B.a01 + 1LL * A.a11 * B.a11;
    Mat C;
    C.a00 = (int)(x00 % MODR);
    C.a01 = (int)(x01 % MODR);
    C.a10 = (int)(x10 % MODR);
    C.a11 = (int)(x11 % MODR);
    return C;
}

static Mat id() { return {1 % MODR, 0, 0, 1 % MODR}; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> MODR >> n >> m;

    int SZ = 1;
    while (SZ < n) SZ <<= 1;

    vector<Mat> seg(2 * SZ, id());

    for (int i = 0; i < n; i++) {
        Mat x;
        cin >> x.a00 >> x.a01 >> x.a10 >> x.a11;
        x.a00 %= MODR; x.a01 %= MODR; x.a10 %= MODR; x.a11 %= MODR;
        seg[SZ + i] = x;
    }
    for (int i = SZ - 1; i >= 1; --i) seg[i] = mul(seg[i << 1], seg[i << 1 | 1]);

    auto range_prod = [&](int l, int r) { // [l, r)
        Mat left = id(), right = id();
        for (l += SZ, r += SZ; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = mul(left, seg[l++]);
            if (r & 1) right = mul(seg[--r], right);
        }
        return mul(left, right);
    };

    for (int qi = 0; qi < m; qi++) {
        int l, r;
        cin >> l >> r;
        Mat ans = range_prod(l - 1, r); // to 0-based, inclusive r -> [l-1, r)
        cout << ans.a00 << " " << ans.a01 << "\n";
        cout << ans.a10 << " " << ans.a11 << "\n";
        if (qi + 1 != m) cout << "\n";
    }

    return 0;
}
