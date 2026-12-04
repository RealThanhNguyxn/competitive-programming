#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
using i128 = __int128_t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<int64> A(N), B(N);
        for (auto& x : A) cin >> x;
        for (auto& x : B) cin >> x;
        vector<pair<int64, int64>> v;
        for (int i = 0; i < N; i++) {
            if (A[i] != 0 || B[i] != 0) v.push_back({A[i], B[i]});
        }
        i128 best = 0;
        int M = (int)v.size();
        // Candidate subsets: sweep intervals between critical directions. For each
        // v[i], the interval after its counterclockwise perpendicular gives
        // {cross > 0} plus collinear opposite vectors; the interval after its
        // clockwise perpendicular gives {cross < 0} plus collinear same-direction ones.
        for (int i = 0; i < M; i++) {
            int64 sxPos = 0, syPos = 0, sxNeg = 0, syNeg = 0;
            for (int j = 0; j < M; j++) {
                int64 cr = v[i].first * v[j].second - v[i].second * v[j].first;
                int64 dt = v[i].first * v[j].first + v[i].second * v[j].second;
                if (cr > 0) {
                    sxPos += v[j].first;
                    syPos += v[j].second;
                } else if (cr < 0) {
                    sxNeg += v[j].first;
                    syNeg += v[j].second;
                } else if (dt < 0) {
                    // Collinear opposite direction: in the interval after the
                    // counterclockwise perpendicular of v[i].
                    sxPos += v[j].first;
                    syPos += v[j].second;
                } else if (dt > 0) {
                    // Collinear same direction: in the interval after the
                    // clockwise perpendicular of v[i].
                    sxNeg += v[j].first;
                    syNeg += v[j].second;
                }
            }
            i128 c1 = (i128)sxPos * sxPos + (i128)syPos * syPos;
            i128 c2 = (i128)sxNeg * sxNeg + (i128)syNeg * syNeg;
            best = max(best, max(c1, c2));
        }
        // Print __int128.
        string out;
        i128 tmp = best;
        if (tmp == 0) out = "0";
        while (tmp > 0) {
            int digit = (int)(tmp % 10);
            out.push_back('0' + digit);
            tmp /= 10;
        }
        reverse(out.begin(), out.end());
        cout << out << "\n";
    }
    return 0;
}
