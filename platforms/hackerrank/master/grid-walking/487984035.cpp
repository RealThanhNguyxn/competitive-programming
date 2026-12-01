#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'gridWalking' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER m
 *  2. INTEGER_ARRAY x
 *  3. INTEGER_ARRAY D
 */

int gridWalking(int m, vector<int> x, vector<int> D) {
    const long long MOD = 1000000007LL;
    int n = (int)x.size();
    vector<vector<long long>> C(m + 1, vector<long long>(m + 1, 0));
    for (int i = 0; i <= m; i++) {
        C[i][0] = 1;
        C[i][i] = 1;
        for (int j = 1; j < i; j++) {
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
    }
    vector<long long> dp(m + 1, 0);
    dp[0] = 1;
    for (int dim = 0; dim < n; dim++) {
        int start = x[dim];
        int limit = D[dim];
        int lo = max(1, start - m);
        int hi = min(limit, start + m);
        int width = hi - lo + 1;
        vector<long long> ways(m + 1, 0);
        vector<long long> cur(width, 0);
        vector<long long> nxt(width, 0);
        cur[start - lo] = 1;
        ways[0] = 1;
        for (int step = 1; step <= m; step++) {
            fill(nxt.begin(), nxt.end(), 0);
            long long total = 0;
            for (int pos = 0; pos < width; pos++) {
                long long val = 0;
                if (pos > 0) {
                    val += cur[pos - 1];
                }
                if (pos + 1 < width) {
                    val += cur[pos + 1];
                }
                nxt[pos] = val % MOD;
                total = (total + nxt[pos]) % MOD;
            }
            ways[step] = total;
            cur = nxt;
        }
        vector<long long> ndp(m + 1, 0);
        for (int used = 0; used <= m; used++) {
            if (dp[used] == 0) {
                continue;
            }
            for (int k = 0; k + used <= m; k++) {
                long long add = dp[used] * ways[k] % MOD * C[used + k][k] % MOD;
                ndp[used + k] = (ndp[used + k] + add) % MOD;
            }
        }
        dp = ndp;
    }
    return (int)dp[m];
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

        string x_temp_temp;
        getline(cin, x_temp_temp);

        vector<string> x_temp = split(rtrim(x_temp_temp));

        vector<int> x(n);

        for (int i = 0; i < n; i++) {
            int x_item = stoi(x_temp[i]);

            x[i] = x_item;
        }

        string D_temp_temp;
        getline(cin, D_temp_temp);

        vector<string> D_temp = split(rtrim(D_temp_temp));

        vector<int> D(n);

        for (int i = 0; i < n; i++) {
            int D_item = stoi(D_temp[i]);

            D[i] = D_item;
        }

        int result = gridWalking(m, x, D);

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
