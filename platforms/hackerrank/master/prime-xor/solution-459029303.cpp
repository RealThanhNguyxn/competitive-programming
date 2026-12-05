#include <bits/stdc++.h>
using namespace std;

static const int MAXX = 8192;
static const int LO = 3500;
static const int HI = 4500;
static const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<char> isPrime(MAXX, 1);
    isPrime[0] = isPrime[1] = 0;
    for (int i = 2; i * i < MAXX; i++) if (isPrime[i]) {
        for (int j = i * i; j < MAXX; j += i) isPrime[j] = 0;
    }

    int q;
    cin >> q;
    while (q--) {
        int n;
        cin >> n;

        static int freq[HI + 1];
        memset(freq, 0, sizeof(freq));

        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            if (x >= 0 && x <= HI) freq[x]++;
        }

        vector<long long> dp(MAXX, 0), ndp(MAXX, 0);
        dp[0] = 1;

        for (int x = LO; x <= HI; x++) {
            int c = freq[x];
            if (!c) continue;

            long long evenWays = (c / 2) + 1;
            long long oddWays = (c + 1) / 2;

            for (int j = 0; j < MAXX; j++) {
                long long v1 = (dp[j] * evenWays) % MOD;
                long long v2 = (dp[j ^ x] * oddWays) % MOD;
                long long val = v1 + v2;
                if (val >= MOD) val -= MOD;
                ndp[j] = val;
            }
            dp.swap(ndp);
        }

        long long ans = 0;
        for (int v = 2; v < MAXX; v++) {
            if (isPrime[v]) {
                ans += dp[v];
                if (ans >= MOD) ans -= MOD;
            }
        }

        cout << ans << "\n";
    }

    return 0;
}
