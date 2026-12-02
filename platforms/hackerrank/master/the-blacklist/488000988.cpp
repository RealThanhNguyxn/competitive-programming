#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'blacklist' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts 2D_INTEGER_ARRAY amounts as parameter.
 */

int blacklist(vector<vector<int>> amounts) {
    int k = (int)amounts.size();
    int n = (int)amounts[0].size();
    vector<vector<int>> pref(k, vector<int>(n + 1, 0));
    for (int m = 0; m < k; m++) {
        for (int j = 0; j < n; j++) {
            pref[m][j + 1] = pref[m][j] + amounts[m][j];
        }
    }
    int masks = 1 << k;
    const int INF = 1000000000;
    vector<vector<int>> dp(masks, vector<int>(n + 1, INF));
    dp[0][0] = 0;
    for (int mask = 0; mask < masks; mask++) {
        for (int i = 0; i <= n; i++) {
            if (dp[mask][i] == INF) {
                continue;
            }
            for (int m = 0; m < k; m++) {
                if (mask & (1 << m)) {
                    continue;
                }
                int nmask = mask | (1 << m);
                for (int j = i + 1; j <= n; j++) {
                    int cand = dp[mask][i] + pref[m][j] - pref[m][i];
                    if (cand < dp[nmask][j]) {
                        dp[nmask][j] = cand;
                    }
                }
            }
        }
    }
    int ans = INF;
    for (int mask = 0; mask < masks; mask++) {
        if (dp[mask][n] < ans) {
            ans = dp[mask][n];
        }
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    vector<vector<int>> amounts(k);

    for (int i = 0; i < k; i++) {
        amounts[i].resize(n);

        string amounts_row_temp_temp;
        getline(cin, amounts_row_temp_temp);

        vector<string> amounts_row_temp = split(rtrim(amounts_row_temp_temp));

        for (int j = 0; j < n; j++) {
            int amounts_row_item = stoi(amounts_row_temp[j]);

            amounts[i][j] = amounts_row_item;
        }
    }

    int result = blacklist(amounts);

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
