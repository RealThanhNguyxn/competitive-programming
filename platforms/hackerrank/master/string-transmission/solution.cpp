#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'stringTransmission' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. STRING s
 */

int stringTransmission(int k, string s) {
    const long long MOD = 1000000007LL;
string clean = "";
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '0' || s[i] == '1') {
            clean += s[i];
        }
    }
    s = clean;
    int n = (int)s.size();
    vector<long long> C(n + 1, 0);
    C[0] = 1;
    for (int i = 1; i <= n; i++) {
        C[i] = 1;
        for (int j = i - 1; j >= 1; j--) {
            C[j] = (C[j] + C[j - 1]) % MOD;
        }
    }
    long long total = 0;
    for (int i = 0; i <= k && i <= n; i++) {
        total = (total + C[i]) % MOD;
    }
    int half = n / 2;
    vector<long long> F(half + 1, 0);
    vector<long long> prim(half + 1, 0);
    vector<long long> pow2(half + 1, 1);
    for (int i = 1; i <= half; i++) {
        pow2[i] = (pow2[i - 1] * 2) % MOD;
    }
    int kk = k;
    bool flip = false;
    if (k > n - k - 1) {
        kk = n - k - 1;
        flip = true;
    }
    for (int p = 1; p <= half; p++) {
        long long fp = 0;
        if (kk < 0) {
            fp = pow2[p];
        } else {
            vector<long long> dp(kk + 1, 0);
            dp[0] = 1;
            for (int r = 0; r < p; r++) {
                int c0 = 0;
                int c1 = 0;
                for (int pos = r; pos < n; pos += p) {
                    if (s[pos] == '0') {
                        c0++;
                    } else {
                        c1++;
                    }
                }
                vector<long long> ndp(kk + 1, 0);
                for (int t = 0; t <= kk; t++) {
                    if (dp[t] == 0) {
                        continue;
                    }
                    if (t + c1 <= kk) {
                        ndp[t + c1] = (ndp[t + c1] + dp[t]) % MOD;
                    }
                    if (t + c0 <= kk) {
                        ndp[t + c0] = (ndp[t + c0] + dp[t]) % MOD;
                    }
                }
                dp.swap(ndp);
            }
            long long sum = 0;
            for (int t = 0; t <= kk; t++) {
                sum = (sum + dp[t]) % MOD;
            }
            if (flip) {
                fp = (pow2[p] - sum + MOD) % MOD;
            } else {
                fp = sum;
            }
        }
        F[p] = fp;
        long long mp = fp;
        for (int d = 1; d < p; d++) {
            if (p % d == 0) {
                mp = (mp - prim[d] + MOD) % MOD;
            }
        }
        prim[p] = mp;
    }
    long long periodic = 0;
    for (int p = 1; p <= half; p++) {
        if (n % p == 0) {
            periodic = (periodic + prim[p]) % MOD;
        }
    }
    long long ans = (total - periodic + MOD) % MOD;
    return (int)ans;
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

        int k = stoi(first_multiple_input[1]);

        string s;
        getline(cin, s);

        int result = stringTransmission(k, s);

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
