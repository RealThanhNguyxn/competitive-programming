#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

static inline int64 ceil_div2(int64 a) {
    // ceil(a / 2)
    return (a >= 0 ? (a + 1) / 2 : a / 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        // x-part
        int64 dx = 0, minx = 0;
        for (char c : s) {
            dx += (c == '(' ? 1 : -1);
            minx = min(minx, dx);
        }
        int64 A = max<int64>(0, -minx);

        // y-part for start parity 0 / 1
        auto calcY = [&](int startParity) -> pair<int64, int64> {
            int p = startParity;
            int64 y = 0, miny = 0;
            for (char c : s) {
                if (c == '(') {
                    y += (p == 0 ? 1 : -1);
                } else {
                    p ^= 1;
                }
                miny = min(miny, y);
            }
            return {y, max<int64>(0, -miny)};
        };

        auto [dy0, B0] = calcY(0);
        auto [dy1, B1] = calcY(1);

        const int64 INF = (int64)4e18;
        int64 ans = INF;

        // ----- Case 1: X = L^f -----
        {
            int64 f = max({0LL, A, B0});

            // Non-special suffix formula is invalid only if this exact f
            // makes x' = 0 and y' even.
            if (f == -dx && ((f + dy0) & 1LL) == 0) {
                ++f;
            }

            ans = min(ans, 4 * f + dx + 2 * dy0 - 1);

            // Special suffix: x' = 0 and y' even
            int64 fs = -dx;
            if (fs >= 0 && fs >= A && fs >= B0 && (((fs + dy0) & 1LL) == 0)) {
                ans = min(ans, fs + 3 + 2 * (fs + dy0));
            }
        }

        // ----- Case 2: X = L^f R L^g -----
        {
            int64 f = max({1LL, B1, ceil_div2(A + B1 + 1)});

            int64 L = max<int64>(0, A - f + 1);
            int64 R = f - B1;
            int64 gSpecial = 1 - dx - f; // x' = 0

            bool forcedSpecial =
                (L == R && L == gSpecial &&
                 (((2 * f + dx - 1 + dy1) & 1LL) == 0));

            if (forcedSpecial) ++f;

            ans = min(ans, 4 * f + dx + 2 * dy1 - 1);

            // Special suffix
            // Need g = 1 - dx - f, and minimize f
            if (A <= -dx && (((dx + dy1 - 1) & 1LL) == 0)) {
                int64 fs = max({1LL, ceil_div2(1 - dx), ceil_div2(B1 - dx + 1)});
                if (fs <= 1 - dx) {
                    int64 yFinal = 2 * fs + dx - 1 + dy1;
                    ans = min(ans, (2 - dx) + 3 + 2 * yFinal);
                }
            }
        }

        // ----- Case 3: X = L^f R L^g R -----
        {
            int64 f = max({1LL, B0, ceil_div2(A + B0 + 2)});

            int64 L = max<int64>(0, A - f + 2);
            int64 R = f - B0;
            int64 gSpecial = 2 - dx - f; // x' = 0

            bool forcedSpecial =
                (L == R && L == gSpecial &&
                 (((2 * f + dx - 2 + dy0) & 1LL) == 0));

            if (forcedSpecial) ++f;

            ans = min(ans, 4 * f + dx + 2 * dy0 - 1);

            // Special suffix
            if (A <= -dx && (((dx + dy0) & 1LL) == 0)) {
                int64 fs = max({1LL, ceil_div2(2 - dx), ceil_div2(B0 - dx + 2)});
                if (fs <= 2 - dx) {
                    int64 yFinal = 2 * fs + dx - 2 + dy0;
                    ans = min(ans, (4 - dx) + 3 + 2 * yFinal);
                }
            }
        }

        cout << ans << '\n';
    }

    return 0;
}