#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'arrayMerging' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY m as parameter.
 */

int arrayMerging(vector<int> m) {
    const long long MOD = 1000000007LL;
    int n = (int)m.size();
    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    vector<long long> invFact(n + 1, 1);
    long long base = fact[n];
    long long exp = MOD - 2;
    long long pw = 1;
    while (exp > 0) {
        if (exp & 1) {
            pw = pw * base % MOD;
        }
        base = base * base % MOD;
        exp >>= 1;
    }
    invFact[n] = pw;
    for (int i = n; i > 0; i--) {
        invFact[i - 1] = invFact[i] * i % MOD;
    }
    vector<vector<long long>> perm(n + 1, vector<long long>(n + 1, 0));
    for (int t = 0; t <= n; t++) {
        for (int j = 0; j <= t; j++) {
            perm[t][j] = fact[t] * invFact[t - j] % MOD;
        }
    }
    vector<int> run(n, 1);
    for (int i = 1; i < n; i++) {
        if (m[i] > m[i - 1]) {
            run[i] = run[i - 1] + 1;
        } else {
            run[i] = 1;
        }
    }
    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            if (j > run[i - 1]) {
                dp[i][j] = 0;
                continue;
            }
            if (i == j) {
                dp[i][j] = 1;
                continue;
            }
            __int128 sum = 0;
            for (int t = j; t <= i - j; t++) {
                sum += (__int128)dp[i - j][t] * perm[t][j];
            }
            dp[i][j] = (long long)(sum % MOD);
        }
    }
    long long ans = 0;
    for (int j = 1; j <= n; j++) {
        ans += dp[n][j];
        if (ans >= MOD) {
            ans -= MOD;
        }
    }
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string m_count_temp;
    getline(cin, m_count_temp);

    int m_count = stoi(ltrim(rtrim(m_count_temp)));

    string m_temp_temp;
    getline(cin, m_temp_temp);

    vector<string> m_temp = split(rtrim(m_temp_temp));

    vector<int> m(m_count);

    for (int i = 0; i < m_count; i++) {
        int m_item = stoi(m_temp[i]);

        m[i] = m_item;
    }

    int result = arrayMerging(m);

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
