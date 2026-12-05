#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'simpleGame' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 *  3. INTEGER k
 */

int simpleGame(int n, int m, int k) {
    const int MOD = 1000000007;
    if (m > n) {
        return 0;
    }
    vector<int> g(n + 1, 0);
    if (k == 2) {
        for (int i = 1; i <= n; i++) {
            g[i] = (i - 1) % 2;
        }
    } else if (k == 3) {
        g[1] = 0;
        for (int x = 2; x <= n; x++) {
            bool seen[4096] = {false};
            for (int a = 1; a < x; a++) {
                seen[g[a] ^ g[x - a]] = true;
            }
            for (int a = 1; a < x; a++) {
                for (int b = 1; b < x - a; b++) {
                    int c = x - a - b;
                    seen[g[a] ^ g[b] ^ g[c]] = true;
                }
            }
            int mex = 0;
            while (mex < 4096 && seen[mex]) {
                mex++;
            }
            g[x] = mex;
        }
    } else {
        for (int i = 1; i <= n; i++) {
            g[i] = i - 1;
        }
    }
    if (k >= 4) {
        int q = n - m;
        int V = 1;
        while (V <= q) {
            V <<= 1;
        }
        vector<long long> fact(n + 1, 1);
        for (int i = 1; i <= n; i++) {
            fact[i] = fact[i - 1] * i % MOD;
        }
        auto modPow = [&](long long a, long long e) {
            long long r = 1;
            while (e > 0) {
                if (e & 1) {
                    r = r * a % MOD;
                }
                a = a * a % MOD;
                e >>= 1;
            }
            return r;
        };
        long long total = fact[n - 1] * modPow(fact[m - 1], MOD - 2) % MOD;
        total = total * modPow(fact[n - m], MOD - 2) % MOD;
        long long sumHat = 0;
        vector<int> dp(q + 1, 0);
        vector<int> ndp(q + 1, 0);
        for (int f = 0; f < V; f++) {
            int L = 1;
            while (L <= f) {
                L <<= 1;
            }
            int kk = 0;
            while ((1 << kk) < L) {
                kk++;
            }
            fill(dp.begin(), dp.end(), 0);
            dp[0] = 1;
            for (int step = 0; step < m; step++) {
                for (int b = 0; b < kk; b++) {
                    int d = 1 << b;
                    int eps = ((f >> b) & 1) ? MOD - 1 : 1;
                    for (int s = q; s >= d; s--) {
                        dp[s] = (dp[s] + (long long)eps * dp[s - d]) % MOD;
                    }
                }
                for (int s = 0; s <= q; s++) {
                    long long val = dp[s];
                    if (s >= L) {
                        val += ndp[s - L];
                    }
                    ndp[s] = (int)(val % MOD);
                }
                dp.swap(ndp);
            }
            sumHat += dp[q];
            if (sumHat >= MOD) {
                sumHat -= MOD;
            }
        }
        long long count0 = sumHat * modPow(V, MOD - 2) % MOD;
        long long ans = (total - count0 + MOD) % MOD;
        return (int)ans;
    }
    int maxG = 0;
    for (int i = 1; i <= n; i++) {
        if (g[i] > maxG) {
            maxG = g[i];
        }
    }
    int V = 1;
    while (V <= maxG) {
        V <<= 1;
    }
    vector<vector<int>> dp(n + 1, vector<int>(V, 0));
    vector<vector<int>> ndp(n + 1, vector<int>(V, 0));
    dp[0][0] = 1;
    for (int step = 0; step < m; step++) {
        for (int i = 0; i <= n; i++) {
            fill(ndp[i].begin(), ndp[i].end(), 0);
        }
        for (int p = 1; p <= n; p++) {
            int gv = g[p];
            for (int s = 0; s + p <= n; s++) {
                for (int v = 0; v < V; v++) {
                    int val = dp[s][v];
                    if (val != 0) {
                        int nv = v ^ gv;
                        ndp[s + p][nv] += val;
                        if (ndp[s + p][nv] >= MOD) {
                            ndp[s + p][nv] -= MOD;
                        }
                    }
                }
            }
        }
        dp.swap(ndp);
    }
    long long total = 0;
    for (int v = 0; v < V; v++) {
        total += dp[n][v];
    }
    total %= MOD;
    long long ans = (total - dp[n][0] + MOD) % MOD;
    return (int)ans;

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int k = stoi(first_multiple_input[2]);

    int result = simpleGame(n, m, k);

    fout << result << "\n";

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
