#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'dortmundDilemma' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER k
 */

int dortmundDilemma(int n, int k) {
    const int MOD = 1000000009;
    static vector<vector<int>> aTab;
    static vector<vector<int>> tTab;
    static int computed = 0;
    if (computed == 0) {
        aTab.assign(2, vector<int>(27, 0));
        tTab.assign(2, vector<int>(27, 0));
        aTab[1][1] = 26;
        tTab[1][1] = 26;
        computed = 1;
    }
    while (computed < n) {
        int cur = computed + 1;
        if ((int)aTab.size() <= cur) {
            aTab.resize(cur + 1, vector<int>(27, 0));
            tTab.resize(cur + 1, vector<int>(27, 0));
        }
        for (int j = 1; j <= 26; j++) {
            long long tv = (long long)j * tTab[cur - 1][j] + (long long)(27 - j) * tTab[cur - 1][j - 1];
            tTab[cur][j] = (int)(tv % MOD);
            long long av = (long long)j * aTab[cur - 1][j] + (long long)(27 - j) * aTab[cur - 1][j - 1];
            if (cur % 2 == 0) {
                av -= aTab[cur / 2][j];
            }
            av %= MOD;
            if (av < 0) {
                av += MOD;
            }
            aTab[cur][j] = (int)av;
        }
        computed = cur;
    }
    if (k < 1 || k > 26) {
        return 0;
    }
    int ans = tTab[n][k] - aTab[n][k];
    ans %= MOD;
    if (ans < 0) {
        ans += MOD;
    }
    return ans;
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

        int result = dortmundDilemma(n, k);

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
