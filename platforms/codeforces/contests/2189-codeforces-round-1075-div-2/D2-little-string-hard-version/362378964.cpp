#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1'000'000'007;

static long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    // Precompute pow2 up to 2e5
    const int MAXN = 200000;
    vector<int> pow2(MAXN + 5, 1);
    for (int i = 1; i < (int)pow2.size(); i++) {
        pow2[i] = (int)((pow2[i - 1] * 2LL) % MOD);
    }

    while (T--) {
        int n;
        long long c;
        cin >> n >> c;
        string s;
        cin >> s;

        // Must have w1 = 1 and wn = 1, otherwise f(w)=0 => always divisible by c
        if (s[0] == '0' || s[n - 1] == '0') {
            cout << -1 << "\n";
            continue;
        }
        // If s1 is '?', it is forced to '1' (since w1 cannot be 0)
        if (s[0] == '?') s[0] = '1';
        // If sn is '?', choose '1' (no factor, but validity)
        if (s[n - 1] == '?') s[n - 1] = '1';

        long long c_rem = c;
        long long b_mod = 1;

        vector<int> Q; // indices i (1..n-1) where s_i == '?'
        Q.reserve(n);

        for (int i = 1; i <= n - 1; i++) {
            char ch = s[i - 1];
            if (ch == '?') {
                Q.push_back(i);
                continue;
            }
            long long factor;
            if (ch == '1') factor = 2;
            else factor = (long long)(i - 1); // ch == '0'

            // i=1 and s1=0 already handled; otherwise factor >= 1
            b_mod = (b_mod * (factor % MOD)) % MOD;

            long long g = gcdll(c_rem, factor);
            c_rem /= g;
        }

        long long c_prime = c_rem;
        if (c_prime == 1) {
            cout << -1 << "\n";
            continue;
        }

        auto is_pow2 = [&](long long x) -> bool {
            return x > 0 && (x & (x - 1)) == 0;
        };

        long long x_mod = 1;

        if (!is_pow2(c_prime)) {
            // Minimal per-position: i==2 -> choose 1 (w2=0), else choose 2
            int cnt2 = 0;
            for (int i : Q) {
                if (i == 2) continue; // factor 1
                cnt2++;
            }
            x_mod = pow2[cnt2];
        } else {
            // c' = 2^p, need v2(x) < p
            int p = __builtin_ctzll((unsigned long long)c_prime);

            int forced = 0;             // positions where both choices are even => must contribute >=1 to v2
            vector<int> oddChoices;      // values (i-1) for even i>=4 where we can choose odd instead of 2
            oddChoices.reserve(Q.size());

            for (int i : Q) {
                if (i == 2) {
                    // choose factor 1 always (best), contributes 0 to v2
                    continue;
                }
                if (i % 2 == 1) {
                    // i odd (>=3): alternative (i-1) is even, can't avoid v2>=1
                    forced++;
                } else {
                    // i even (>=4): alternative (i-1) is odd
                    oddChoices.push_back(i - 1);
                }
            }

            if (forced >= p) {
                cout << -1 << "\n";
                continue;
            }

            int capacity = (p - 1) - forced; // how many of oddChoices we can convert to factor 2
            sort(oddChoices.begin(), oddChoices.end(), greater<int>());

            int take2 = min(capacity, (int)oddChoices.size());
            int total2 = forced + take2;

            x_mod = pow2[total2];

            for (int idx = take2; idx < (int)oddChoices.size(); idx++) {
                x_mod = (x_mod * (oddChoices[idx] % MOD)) % MOD;
            }
        }

        long long ans = (b_mod * (x_mod % MOD)) % MOD;
        cout << ans << "\n";
    }
    return 0;
}
