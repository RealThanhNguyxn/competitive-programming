#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

long long mod_pow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = (r * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return r;
}
long long mod_inv(long long a) { return mod_pow((a % MOD + MOD) % MOD, MOD - 2); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    const int MAXN = 3000;
    vector<long long> fact(MAXN + 1), invfact(MAXN + 1);
    fact[0] = 1;
    for (int i = 1; i <= MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXN] = mod_inv(fact[MAXN]);
    for (int i = MAXN; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    while (t--) {
        int n;
        long long x0;
        cin >> n >> x0;

        vector<long long> mult;
        mult.reserve(n);

        long long addSum = 0;   // modulo MOD
        long long prodAll = 1;  // product of all multipliers

        for (int i = 0; i < n; i++) {
            string op;
            cin >> op;
            char c = op[0];
            long long y = stoll(op.substr(1));

            if (c == '+') {
                addSum = (addSum + (y % MOD)) % MOD;
            } else if (c == '-') {
                addSum = (addSum - (y % MOD)) % MOD;
            } else if (c == 'x') {
                long long m = y % MOD;
                mult.push_back(m);
                prodAll = (prodAll * m) % MOD;
            } else { // '/'
                long long m = mod_inv(y % MOD);
                mult.push_back(m);
                prodAll = (prodAll * m) % MOD;
            }
        }

        addSum %= MOD;
        if (addSum < 0) addSum += MOD;

        int k = (int)mult.size();
        vector<long long> e(k + 1, 0);
        e[0] = 1;

        for (long long m : mult) {
            for (int s = k; s >= 1; s--) {
                e[s] = (e[s] + e[s - 1] * m) % MOD;
            }
        }

        // C = inv(k+1) * sum_{s=0..k} e_s / C(k,s)
        // inv(C(k,s)) = invfact[k] * fact[s] * fact[k-s]
        long long sumTerm = 0;
        for (int s = 0; s <= k; s++) {
            long long invCks = invfact[k] * fact[s] % MOD * fact[k - s] % MOD;
            sumTerm = (sumTerm + e[s] * invCks) % MOD;
        }
        long long C = sumTerm * mod_inv(k + 1) % MOD;

        long long ans = ( (x0 % MOD) * prodAll + addSum * C ) % MOD;
        if (ans < 0) ans += MOD;
        cout << ans << '\n';
    }
    return 0;
}