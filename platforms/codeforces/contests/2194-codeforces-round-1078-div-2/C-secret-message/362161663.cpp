#include <bits/stdc++.h>
using namespace std;

static inline int lsb_index(uint32_t x) { // x != 0
    return __builtin_ctz(x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;

        vector<uint32_t> mask(n, 0);
        for (int row = 0; row < k; row++) {
            string s;
            cin >> s;
            for (int i = 0; i < n; i++) {
                mask[i] |= 1u << (s[i] - 'a');
            }
        }

        // divisors of n, ascending
        vector<int> divs;
        for (int d = 1; 1LL * d * d <= n; d++) {
            if (n % d == 0) {
                divs.push_back(d);
                if (d * d != n) divs.push_back(n / d);
            }
        }
        sort(divs.begin(), divs.end());

        int best_d = n;
        vector<uint32_t> best_inter; // intersections per residue for best_d

        const uint32_t ALL = (1u << 26) - 1u;

        for (int d : divs) {
            vector<uint32_t> inter(d, ALL);
            bool ok = true;
            for (int r = 0; r < d && ok; r++) {
                uint32_t cur = ALL;
                for (int i = r; i < n; i += d) {
                    cur &= mask[i];
                    if (!cur) { ok = false; break; }
                }
                inter[r] = cur;
            }
            if (ok) {
                best_d = d;
                best_inter = move(inter);
                break;
            }
        }

        // construct answer
        string chosen(best_d, 'a');
        for (int r = 0; r < best_d; r++) {
            int bit = lsb_index(best_inter[r]);
            chosen[r] = char('a' + bit);
        }

        string ans(n, 'a');
        for (int i = 0; i < n; i++) ans[i] = chosen[i % best_d];

        cout << ans << "\n";
    }
    return 0;
}
