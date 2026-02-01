#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;

    vector<pair<long long,long long>> seg(n);
    long long mnL = (long long)4e18, mxR = (long long)-4e18;

    for (int i = 0; i < n; i++) {
        long long l, r;
        cin >> l >> r;
        seg[i] = {l, r};
        mnL = min(mnL, l);
        mxR = max(mxR, r);
    }

    auto cnt_leq = [&](long long x) -> long long {
        long long cnt = 0;
        for (auto [l, r] : seg) {
            if (x < l) continue;
            long long rr = min(r, x);
            cnt += (rr - l + 1);
            if (cnt > k) return k + 1; // cap để khỏi cộng quá lớn (không bắt buộc nhưng an toàn)
        }
        return cnt;
    };

    long long need = k + 1;          // muốn cnt(x) >= need
    long long lo = mnL - 1;          // cnt(lo) = 0 chắc chắn < need
    long long hi = mxR;              // đảm bảo kth tồn tại => cnt(hi) >= need

    while (lo + 1 < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (cnt_leq(mid) >= need) hi = mid;
        else lo = mid;
    }

    cout << hi << "\n";
    return 0;
}
