#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1005060097LL;

long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

// --- NTT under three primes, combined by CRT to get results mod MOD. ---
void ntt(vector<int> &a, bool invert, int mod, int g) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = (int)mod_pow(g, (mod - 1) / len, mod);
        if (invert) wlen = (int)mod_pow(wlen, mod - 2, mod);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < len / 2; ++j) {
                int u = a[i + j];
                int v = (int)(a[i + j + len / 2] * w % mod);
                a[i + j] = u + v < mod ? u + v : u + v - mod;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + mod;
                w = w * wlen % mod;
            }
        }
    }
    if (invert) {
        long long n_inv = mod_pow(n, mod - 2, mod);
        for (int &x : a) x = (int)(x * n_inv % mod);
    }
}

vector<int> multiply_mod_prime(const vector<long long> &a, const vector<long long> &b, int mod, int g) {
    int n1 = (int)a.size(), n2 = (int)b.size();
    int n = 1;
    while (n < n1 + n2 - 1) n <<= 1;
    vector<int> fa(n), fb(n);
    for (int i = 0; i < n1; ++i) fa[i] = (int)(a[i] % mod);
    for (int i = 0; i < n2; ++i) fb[i] = (int)(b[i] % mod);
    ntt(fa, false, mod, g);
    ntt(fb, false, mod, g);
    for (int i = 0; i < n; ++i) fa[i] = (int)((long long)fa[i] * fb[i] % mod);
    ntt(fa, true, mod, g);
    fa.resize(n1 + n2 - 1);
    return fa;
}

vector<long long> multiply(const vector<long long> &a, const vector<long long> &b) {
    if (min(a.size(), b.size()) < 30) {
        vector<long long> result(a.size() + b.size() - 1, 0);
        for (size_t i = 0; i < a.size(); ++i) {
            for (size_t j = 0; j < b.size(); ++j) {
                result[i + j] = (result[i + j] + a[i] * b[j]) % MOD;
            }
        }
        return result;
    }
    const int m1 = 998244353, m2 = 1004535809, m3 = 469762049;
    vector<int> r1 = multiply_mod_prime(a, b, m1, 3);
    vector<int> r2 = multiply_mod_prime(a, b, m2, 3);
    vector<int> r3 = multiply_mod_prime(a, b, m3, 3);
    long long inv_m1_m2 = mod_pow(m1, m2 - 2, m2);
    long long m1m2_mod_m3 = (long long)(m1 % m3) * (m2 % m3) % m3;
    long long inv_m1m2_m3 = mod_pow(m1m2_mod_m3, m3 - 2, m3);
    vector<long long> result(r1.size());
    for (size_t i = 0; i < result.size(); ++i) {
        long long v1 = r1[i];
        long long v2 = (r2[i] - v1) % m2;
        if (v2 < 0) v2 += m2;
        v2 = v2 * inv_m1_m2 % m2;
        long long v3 = (r3[i] - v1 - (long long)m1 * v2) % m3;
        if (v3 < 0) v3 += m3;
        v3 = v3 * inv_m1m2_m3 % m3;
        __int128 value = (__int128)v1 + (__int128)m1 * v2 + (__int128)m1 * m2 * v3;
        result[i] = (long long)(value % MOD);
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    vector<long long> Ns(T);
    vector<int> Ks(T);
    int max_k = 0;
    for (int i = 0; i < T; ++i) {
        cin >> Ns[i] >> Ks[i];
        max_k = max(max_k, Ks[i]);
    }

    vector<long long> factorial(max_k + 1), inv_factorial(max_k + 1);
    factorial[0] = 1;
    for (int i = 1; i <= max_k; ++i) factorial[i] = factorial[i - 1] * i % MOD;
    inv_factorial[max_k] = mod_pow(factorial[max_k], MOD - 2, MOD);
    for (int i = max_k; i > 0; --i) inv_factorial[i - 1] = inv_factorial[i] * i % MOD;

    // Stirling numbers S(K, j) for each distinct K, by convolution:
    // S(K, j) = sum_i (-1)^{j-i} i^K / (i! (j-i)!).
    map<int, vector<long long>> stirling_rows;
    auto get_row = [&](int K) -> const vector<long long> & {
        auto it = stirling_rows.find(K);
        if (it != stirling_rows.end()) return it->second;
        vector<long long> a(K + 1), b(K + 1);
        for (int i = 0; i <= K; ++i) {
            a[i] = mod_pow(i, K, MOD) * inv_factorial[i] % MOD;
            b[i] = inv_factorial[i];
            if (i % 2 == 1) b[i] = (MOD - b[i]) % MOD;
        }
        vector<long long> c = multiply(a, b);
        c.resize(K + 1);
        return stirling_rows.emplace(K, move(c)).first->second;
    };

    long long inv2 = (MOD + 1) / 2;
    string output;
    for (int tc = 0; tc < T; ++tc) {
        long long N = Ns[tc];
        int K = Ks[tc];
        long long n = N - 1;
        const vector<long long> &S = get_row(K);
        long long sum = 0;
        long long falling = 1;              // (n)_j
        long long pow2 = mod_pow(2, n, MOD);  // 2^{n-j}
        int j_max = (int)min<long long>(K, n);
        for (int j = 0; j <= j_max; ++j) {
            sum = (sum + S[j] * falling % MOD * pow2) % MOD;
            falling = falling * ((n - j) % MOD) % MOD;
            pow2 = pow2 * inv2 % MOD;
        }
        long long edges = n * (n - 1) / 2;
        long long answer = (N % MOD) * mod_pow(2, edges, MOD) % MOD * sum % MOD;
        output.append(to_string(answer));
        output.push_back('\n');
    }
    cout << output;
    return 0;
}
