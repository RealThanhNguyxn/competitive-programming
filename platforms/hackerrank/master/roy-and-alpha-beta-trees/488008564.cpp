#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER alpha
 *  2. INTEGER beta
 *  3. INTEGER_ARRAY a
 */

int solve(int alpha, int beta, vector<int> a) {
    const long long MOD = 1000000009LL;
    int n = a.size();
    if (n == 0) {
        return 0;
    }
    sort(a.begin(), a.end());
    vector<long long> cnt(n + 1, 0);
    cnt[0] = 1;
    for (int s = 1; s <= n; s++) {
        long long sum = 0;
        for (int i = 0; i < s; i++) {
            sum = (sum + cnt[i] * cnt[s - 1 - i]) % MOD;
        }
        cnt[s] = sum;
    }
    long long coeff[2];
    coeff[0] = alpha % MOD;
    coeff[1] = (MOD - beta % MOD) % MOD;
    vector<vector<array<long long, 2>>> dp(n, vector<array<long long, 2>>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j][0] = 0;
            dp[i][j][1] = 0;
        }
    }
    for (int len = 1; len <= n; len++) {
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            for (int p = 0; p < 2; p++) {
                long long total = 0;
                for (int m = l; m <= r; m++) {
                    long long leftCnt = cnt[m - l];
                    long long rightCnt = cnt[r - m];
                    long long term = coeff[p] * (a[m] % MOD) % MOD;
                    term = term * leftCnt % MOD * rightCnt % MOD;
                    total = (total + term) % MOD;
                    if (m > l) {
                        total = (total + dp[l][m - 1][p ^ 1] * rightCnt) % MOD;
                    }
                    if (m < r) {
                        total = (total + dp[m + 1][r][p ^ 1] * leftCnt) % MOD;
                    }
                }
                dp[l][r][p] = total % MOD;
            }
        }
    }
    long long ans = dp[0][n - 1][0] % MOD;
    if (ans < 0) {
        ans += MOD;
    }
    return (int)ans;}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int alpha = stoi(first_multiple_input[0]);

        int beta = stoi(first_multiple_input[1]);

        string a_temp_temp;
        getline(cin, a_temp_temp);

        vector<string> a_temp = split(rtrim(a_temp_temp));

        vector<int> a(n);

        for (int i = 0; i < n; i++) {
            int a_item = stoi(a_temp[i]);

            a[i] = a_item;
        }

        int result = solve(alpha, beta, a);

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
