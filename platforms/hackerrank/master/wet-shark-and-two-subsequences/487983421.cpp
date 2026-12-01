#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'twoSubsequences' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY x
 *  2. INTEGER r
 *  3. INTEGER s
 */

int twoSubsequences(vector<int> x, int r, int s) {
    const long long MOD = 1000000007LL;
    if ((r + s) % 2 != 0) {
        return 0;
    }
    int sumA = (r + s) / 2;
    int sumB = (r - s) / 2;
    if (sumA < 0 || sumB < 0) {
        return 0;
    }
    int m = (int)x.size();
    int maxSum = max(sumA, sumB);
    vector<vector<long long>> dp(maxSum + 1, vector<long long>(m + 1, 0));
    dp[0][0] = 1;
    for (int i = 0; i < m; i++) {
        int v = x[i];
        for (int sum = maxSum - v; sum >= 0; sum--) {
            for (int len = i; len >= 0; len--) {
                dp[sum + v][len + 1] = (dp[sum + v][len + 1] + dp[sum][len]) % MOD;
            }
        }
    }
    long long answer = 0;
    for (int len = 1; len <= m; len++) {
        answer = (answer + dp[sumA][len] * dp[sumB][len]) % MOD;
    }
    return (int)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int m = stoi(first_multiple_input[0]);

    int r = stoi(first_multiple_input[1]);

    int s = stoi(first_multiple_input[2]);

    string x_temp_temp;
    getline(cin, x_temp_temp);

    vector<string> x_temp = split(rtrim(x_temp_temp));

    vector<int> x(m);

    for (int i = 0; i < m; i++) {
        int x_item = stoi(x_temp[i]);

        x[i] = x_item;
    }

    int result = twoSubsequences(x, r, s);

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
