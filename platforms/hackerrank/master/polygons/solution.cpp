#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

const int64 P = 1000003;

int64 modpow(int64 a, int64 e) {
    int64 r = 1;
    a %= P;
    while (e) {
        if (e & 1) r = r * a % P;
        a = a * a % P;
        e >>= 1;
    }
    return r;
}

vector<int64> fact, invFact;

// f(n) = n! with all factors of P removed, modulo P.
int64 factUnit(int64 n) {
    if (n == 0) return 1;
    int64 res = fact[n % P];
    if ((n / P) % 2 == 1) res = (P - res) % P;  // Wilson: block product = -1
    return res * factUnit(n / P) % P;
}

int64 vpFact(int64 n) {
    int64 v = 0;
    while (n) {
        n /= P;
        v += n;
    }
    return v;
}

// Returns {v_p(C(n,k)), unit part of C(n,k) mod P}; unit part valid when v == 0 use.
pair<int64, int64> binomUnit(int64 n, int64 k) {
    if (k < 0 || k > n) return {-1, 0};
    int64 v = vpFact(n) - vpFact(k) - vpFact(n - k);
    int64 unit = factUnit(n) * modpow(factUnit(k), P - 2) % P * modpow(factUnit(n - k), P - 2) % P;
    return {v, unit};
}

int64 solveOne(int64 N, int64 K) {
    if (K > N - 3) return 0;
    auto c1 = binomUnit(N - 3, K);
    auto c2 = binomUnit(N + K - 1, K);
    int64 denom = K + 1;
    int64 vDen = 0;
    int64 d = denom;
    while (d % P == 0) {
        d /= P;
        vDen++;
    }
    int64 v = c1.first + c2.first - vDen;
    if (v > 0) return 0;
    int64 ans = c1.second * c2.second % P * modpow(d % P, P - 2) % P;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    fact.assign(P, 1);
    for (int64 i = 1; i < P; i++) fact[i] = fact[i - 1] * i % P;
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int64 N, K;
        cin >> N >> K;
        cout << solveOne(N, K) << "\n";
    }
    return 0;
}
