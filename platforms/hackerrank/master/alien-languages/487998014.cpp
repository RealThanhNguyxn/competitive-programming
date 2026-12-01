#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'alienLanguages' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 */

int alienLanguages(int n, int m) {
    const long long MOD = 100000007LL;
    vector<int> v;
    v.push_back(n);
    while (v.back() > 1) {
        v.push_back(v.back() / 2);
    }
    int C = (int)v.size() - 1;
    v.push_back(0);
    long long fact[20];
    long long invFact[20];
    fact[0] = 1;
    for (int i = 1; i < 20; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    auto modInv = [&](long long a) {
        long long b = MOD;
        long long u = 1;
        long long w = 0;
        while (b > 0) {
            long long q = a / b;
            long long t = a - q * b;
            a = b;
            b = t;
            t = u - q * w;
            u = w;
            w = t;
        }
        long long r = u % MOD;
        if (r < 0) {
            r += MOD;
        }
        return r;
    };
    invFact[19] = modInv(fact[19]);
    for (int i = 19; i > 0; i--) {
        invFact[i - 1] = invFact[i] * i % MOD;
    }
    auto Cnk = [&](long long x, int y) {
        if (y < 0 || x < y) {
            return 0LL;
        }
        long long r = invFact[y];
        for (int t = 0; t < y; t++) {
            r = r * ((x - t) % MOD) % MOD;
        }
        return r;
    };
    long long Csmall[20][20] = {};
    for (int i = 0; i < 20; i++) {
        Csmall[i][0] = 1;
        Csmall[i][i] = 1;
        for (int j = 1; j < i; j++) {
            Csmall[i][j] = (Csmall[i - 1][j - 1] + Csmall[i - 1][j]) % MOD;
        }
    }
    long long pow2[40];
    pow2[0] = 1;
    for (int i = 1; i < 40; i++) {
        pow2[i] = pow2[i - 1] * 2 % MOD;
    }
    vector<vector<int>> idx(C + 1, vector<int>(20, -1));
    vector<pair<int, int>> states;
    for (int d = 0; d <= C; d++) {
        int smax = min(d, v[d]);
        for (int s = 0; s <= smax; s++) {
            idx[d][s] = (int)states.size();
            states.push_back(make_pair(d, s));
        }
    }
    int S = (int)states.size();
    vector<vector<long long>> BC(C + 1, vector<long long>(20, 0));
    for (int d = 0; d <= C; d++) {
        for (int s = 0; s < 20; s++) {
            long long val = Cnk(v[d] + 1, s + 1) - Cnk(v[d + 1] + 1, s + 1);
            val %= MOD;
            if (val < 0) {
                val += MOD;
            }
            BC[d][s] = val;
        }
    }
    vector<vector<long long>> A(S, vector<long long>(S, 0));
    for (int i = 0; i < S; i++) {
        int d = states[i].first;
        int s = states[i].second;
        A[i][idx[0][0]] = (A[i][idx[0][0]] + BC[d][s]) % MOD;
        for (int dp2 = d + 2; dp2 <= C; dp2++) {
            A[i][idx[dp2][0]] = (A[i][idx[dp2][0]] + BC[d][s]) % MOD;
        }
        if (d + 1 <= C) {
            A[i][idx[d + 1][0]] = (A[i][idx[d + 1][0]] + Cnk(v[d] + 1, s + 1)) % MOD;
            for (int u = 0; u <= s + 1; u++) {
                if (s + 1 - u > u) {
                    continue;
                }
                if (idx[d + 1][u] < 0) {
                    continue;
                }
                long long coef = Csmall[u][s + 1 - u] * pow2[2 * u - s - 1] % MOD;
                A[i][idx[d + 1][u]] = (A[i][idx[d + 1][u]] - coef) % MOD;
                if (A[i][idx[d + 1][u]] < 0) {
                    A[i][idx[d + 1][u]] += MOD;
                }
            }
        }
    }
    vector<long long> vec(S, 0);
    for (int i = 0; i < S; i++) {
        vec[i] = BC[states[i].first][states[i].second];
    }
    long long exp = (long long)m - 1;
    vector<vector<long long>> base = A;
    while (exp > 0) {
        if (exp & 1) {
            vector<long long> nv(S, 0);
            for (int i = 0; i < S; i++) {
                long long sum = 0;
                for (int j = 0; j < S; j++) {
                    sum += base[i][j] * vec[j];
                    if (sum >= (1LL << 62)) {
                        sum %= MOD;
                    }
                }
                nv[i] = sum % MOD;
            }
            vec = nv;
        }
        exp >>= 1;
        if (exp > 0) {
            vector<vector<long long>> nb(S, vector<long long>(S, 0));
            for (int i = 0; i < S; i++) {
                for (int k = 0; k < S; k++) {
                    if (base[i][k] == 0) {
                        continue;
                    }
                    long long aik = base[i][k];
                    for (int j = 0; j < S; j++) {
                        nb[i][j] += aik * base[k][j];
                        if (nb[i][j] >= (1LL << 62)) {
                            nb[i][j] %= MOD;
                        }
                    }
                }
            }
            for (int i = 0; i < S; i++) {
                for (int j = 0; j < S; j++) {
                    nb[i][j] %= MOD;
                }
            }
            base = nb;
        }
    }
    return (int)vec[idx[0][0]];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        int result = alienLanguages(n, m);

        fout << result << "\n";
    }

    fout.close();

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

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
