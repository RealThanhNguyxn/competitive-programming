#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static inline int gc() {
    #ifdef _WIN32
        return getchar();
    #else
        return getchar_unlocked();
    #endif
    }
    template <class T>
    bool readInt(T &out) {
        int c = gc();
        while (c <= ' ' && c != EOF) c = gc();
        if (c == EOF) return false;
        T sign = 1;
        if (c == '-') { sign = -1; c = gc(); }
        T val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = gc();
        }
        out = val * sign;
        return true;
    }
};

int main() {
    const int MAXX = 8192;                 // 2^13
    const int LO = 3500, HI = 4500;
    const long long MOD = 1000000007LL;

    // sieve primes up to 8191
    vector<char> isPrime(MAXX, 1);
    isPrime[0] = isPrime[1] = 0;
    for (int i = 2; i * i < MAXX; i++) if (isPrime[i]) {
        for (int j = i * i; j < MAXX; j += i) isPrime[j] = 0;
    }

    FastScanner fs;
    int q;
    if (!fs.readInt(q)) return 0;

    while (q--) {
        int n;
        fs.readInt(n);

        static int freq[4501];
        memset(freq, 0, sizeof(freq));

        for (int i = 0; i < n; i++) {
            int x; fs.readInt(x);
            if (x >= 0 && x <= 4500) freq[x]++;
        }

        vector<long long> dp(MAXX, 0), ndp(MAXX, 0);
        dp[0] = 1;

        for (int x = LO; x <= HI; x++) {
            int c = freq[x];
            if (c == 0) continue;

            long long evenWays = (c / 2) + 1;      // chọn 0,2,4,...,c (nếu c chẵn)
            long long oddWays  = (c + 1) / 2;      // chọn 1,3,5,...

            for (int j = 0; j < MAXX; j++) {
                long long v1 = (dp[j] * evenWays) % MOD;
                long long v2 = (dp[j ^ x] * oddWays) % MOD;
                ndp[j] = v1 + v2;
                if (ndp[j] >= MOD) ndp[j] -= MOD;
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

        cout << ans % MOD << "\n";
    }

    return 0;
}
