#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'squareSubsequences' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING s as parameter.
 */

int squareSubsequences(string s) {
    const int MOD = 1000000007;
    int n = (int)s.size();
    long long ans = 0;
    vector<vector<int>> C(n + 1, vector<int>(n + 1, 0));
    for (int m = 1; m < n; m++) {
        int leftLen = m;
        int rightLen = n - m;
        for (int i = 0; i <= leftLen; i++) {
            C[i][0] = 1;
        }
        for (int j = 0; j <= rightLen; j++) {
            C[0][j] = 1;
        }
        for (int i = 1; i <= leftLen; i++) {
            for (int j = 1; j <= rightLen; j++) {
                long long val = (long long)C[i - 1][j] + C[i][j - 1] - C[i - 1][j - 1];
                if (s[i - 1] == s[m + j - 1]) {
                    val += C[i - 1][j - 1];
                }
                val %= MOD;
                if (val < 0) {
                    val += MOD;
                }
                C[i][j] = (int)val;
            }
        }
        ans += C[leftLen][rightLen] - C[leftLen - 1][rightLen];
    }
    ans %= MOD;
    if (ans < 0) {
        ans += MOD;
    }
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string s;
        getline(cin, s);

        int result = squareSubsequences(s);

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
