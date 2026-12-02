#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



int main()
{
    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        static vector<int> answers;
        static bool initialized = false;
        if (!initialized) {
            initialized = true;
            const int MOD = 663224321;
            const int MAXN = 100000;
            auto modpow = [&](long long a, long long e) {
                long long r = 1;
                while (e > 0) {
                    if (e & 1) {
                        r = r * a % MOD;
                    }
                    a = a * a % MOD;
                    e >>= 1;
                }
                return (int)r;
            };
            int primitive = 2;
            {
                int factors[4] = {2, 5, 11, 23};
                for (int g = 2; g < 100; g++) {
                    bool ok = true;
                    for (int i = 0; i < 4; i++) {
                        if (modpow(g, (MOD - 1) / factors[i]) == 1) {
                            ok = false;
                            break;
                        }
                    }
                    if (ok) {
                        primitive = g;
                        break;
                    }
                }
            }
            struct NTTops {
                static int modpow2(long long a, long long e, int mod, int prim) {
                    long long r = 1;
                    while (e > 0) {
                        if (e & 1) {
                            r = r * a % mod;
                        }
                        a = a * a % mod;
                        e >>= 1;
                    }
                    return (int)r;
                }
                static void ntt(vector<int> & a, bool invert, int mod, int prim) {
                    int n = (int)a.size();
                    for (int i = 1, j = 0; i < n; i++) {
                        int bit = n >> 1;
                        for (; j & bit; bit >>= 1) {
                            j ^= bit;
                        }
                        j ^= bit;
                        if (i < j) {
                            swap(a[i], a[j]);
                        }
                    }
                    for (int len = 2; len <= n; len <<= 1) {
                        int wlen = modpow2(prim, (mod - 1) / len, mod, prim);
                        if (invert) {
                            wlen = modpow2(wlen, mod - 2, mod, prim);
                        }
                        for (int i = 0; i < n; i += len) {
                            long long w = 1;
                            for (int j = 0; j < len / 2; j++) {
                                int u = a[i + j];
                                int v = (int)(a[i + j + len / 2] * w % mod);
                                int x = u + v;
                                if (x >= mod) {
                                    x -= mod;
                                }
                                a[i + j] = x;
                                int y = u - v;
                                if (y < 0) {
                                    y += mod;
                                }
                                a[i + j + len / 2] = y;
                                w = w * wlen % mod;
                            }
                        }
                    }
                    if (invert) {
                        int nInv = modpow2(n, mod - 2, mod, prim);
                        for (int i = 0; i < n; i++) {
                            a[i] = (int)((long long)a[i] * nInv % mod);
                        }
                    }
                }
                static vector<int> multiply(const vector<int> & a, const vector<int> & b, int mod, int prim) {
                    if (a.empty() || b.empty()) {
                        return vector<int>();
                    }
                    int n1 = (int)a.size();
                    int n2 = (int)b.size();
                    int n = 1;
                    while (n < n1 + n2 - 1) {
                        n <<= 1;
                    }
                    vector<int> fa(a.begin(), a.end());
                    vector<int> fb(b.begin(), b.end());
                    fa.resize(n);
                    fb.resize(n);
                    ntt(fa, false, mod, prim);
                    ntt(fb, false, mod, prim);
                    for (int i = 0; i < n; i++) {
                        fa[i] = (int)((long long)fa[i] * fb[i] % mod);
                    }
                    ntt(fa, true, mod, prim);
                    fa.resize(n1 + n2 - 1);
                    return fa;
                }
            };
            vector<int> fact(MAXN + 1, 1);
            for (int i = 1; i <= MAXN; i++) {
                fact[i] = (int)((long long)fact[i - 1] * i % MOD);
            }
            vector<int> invFact(MAXN + 1, 1);
            invFact[MAXN] = modpow(fact[MAXN], MOD - 2);
            for (int i = MAXN; i > 0; i--) {
                invFact[i - 1] = (int)((long long)invFact[i] * i % MOD);
            }
            vector<int> Tser(MAXN + 1, 0);
            long long curPow = 1;
            long long pow2n = 1;
            for (int i = 0; i <= MAXN; i++) {
                Tser[i] = (int)(curPow * invFact[i] % MOD);
                curPow = curPow * pow2n % MOD;
                pow2n = pow2n * 2 % MOD;
            }
            vector<int> invSer(1, 1);
            int curLen = 1;
            while (curLen <= MAXN) {
                int nextLen = curLen * 2;
                if (nextLen > MAXN + 1) {
                    nextLen = MAXN + 1;
                }
                vector<int> Ttrunc(nextLen, 0);
                for (int i = 0; i < nextLen && i <= MAXN; i++) {
                    Ttrunc[i] = Tser[i];
                }
                vector<int> prod = NTTops::multiply(invSer, Ttrunc, MOD, primitive);
                prod.resize(nextLen);
                for (int i = 0; i < nextLen; i++) {
                    int val = (i == 0 ? 2 : 0) - prod[i];
                    val %= MOD;
                    if (val < 0) {
                        val += MOD;
                    }
                    prod[i] = val;
                }
                vector<int> newInv = NTTops::multiply(invSer, prod, MOD, primitive);
                newInv.resize(nextLen);
                invSer = newInv;
                curLen = nextLen;
                if (curLen >= MAXN + 1) {
                    break;
                }
            }
            vector<int> Tprime(MAXN, 0);
            for (int i = 0; i < MAXN; i++) {
                Tprime[i] = (int)((long long)Tser[i + 1] * (i + 1) % MOD);
            }
            vector<int> Qser = NTTops::multiply(Tprime, invSer, MOD, primitive);
            Qser.resize(MAXN);
            vector<int> invInt(MAXN + 2, 1);
            invInt[1] = 1;
            for (int i = 2; i <= MAXN + 1; i++) {
                invInt[i] = (int)((long long)(MOD - MOD / i) * invInt[MOD % i] % MOD);
            }
            answers.assign(MAXN + 1, 0);
            answers[0] = 0;
            for (int i = 1; i <= MAXN; i++) {
                int cval = (int)((long long)Qser[i - 1] * invInt[i] % MOD);
                answers[i] = (int)((long long)cval * fact[i] % MOD);
            }
        }
        cout << answers[n] << '\n';
    }

    return 0;
}

string ltrim(const string &str) {
    string s(str);
    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}
