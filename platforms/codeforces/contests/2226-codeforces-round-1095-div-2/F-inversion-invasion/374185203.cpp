#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 998244353;
const int MAXN = 2000005;

ll fact[MAXN];

ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) fact[i] = fact[i - 1] * i % MOD;

    const ll inv2 = modpow(2, MOD - 2);

    int T;
    cin >> T;

    while (T--) {
        int n, q;
        cin >> n >> q;

        vector<int> cnt(n + 1, 0), cur(n + 1, 0);

        for (int v = 1; v <= n; v++) {
            cnt[std::gcd(v, n)]++;
        }

        // Average inversions among values 1..n-1:
        // ( C(n-1, 2) / 2 )
        ll base = 1LL * (n - 1) % MOD * (n - 2) % MOD * inv2 % MOD * inv2 % MOD;

        // Product over d < n of P(cnt[d], cur[d])
        ll ways_fixed = 1;

        // Number of still-free slots for values from 1..n-1.
        // If n is not fixed, actual zero positions = free_non_n + 1.
        // If n is fixed, actual zero positions = free_non_n.
        int free_non_n = n - 1;

        // Sum of (n - pos) over zero positions, used only while n is not fixed.
        ll zero_sum = 1LL * n * (n - 1) / 2 % MOD;

        int fixed_n_count = 0;
        ll fixed_n_contrib = 0;

        bool bad = false;

        while (q--) {
            int pos, x;
            cin >> pos >> x;

            ll contrib_pos = n - pos; // 1-indexed position

            if (x == n) {
                fixed_n_count++;

                if (fixed_n_count == 1) {
                    fixed_n_contrib = contrib_pos % MOD;
                } else {
                    bad = true;
                }
            } else {
                if (fixed_n_count == 0) {
                    zero_sum = (zero_sum - contrib_pos) % MOD;
                    if (zero_sum < 0) zero_sum += MOD;
                }

                if (cur[x] >= cnt[x]) {
                    bad = true;
                } else {
                    ways_fixed = ways_fixed * (cnt[x] - cur[x]) % MOD;
                }

                cur[x]++;
                free_non_n--;

                if (free_non_n < 0) bad = true;
            }

            if (bad) {
                cout << 0 << '\n';
                continue;
            }

            ll ans;

            if (fixed_n_count == 0) {
                // n can be placed in any zero position.
                int zero_positions = free_non_n + 1;

                ans = ways_fixed;
                ans = ans * fact[free_non_n] % MOD;
                ans = ans * ((1LL * zero_positions * base + zero_sum) % MOD) % MOD;
            } else {
                // n is forced at one position.
                ans = ways_fixed;
                ans = ans * fact[free_non_n] % MOD;
                ans = ans * ((base + fixed_n_contrib) % MOD) % MOD;
            }

            cout << ans << '\n';
        }
    }

    return 0;
}