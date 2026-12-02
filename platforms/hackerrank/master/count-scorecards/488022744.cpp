#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'countScorecards' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY s as parameter.
 */

int countScorecards(vector<int> s) {
    const int MOD = 1000000007;
    int n = (int)s.size();
    int total = n * (n - 1) / 2;
    vector<int> fixedCount(n, 0);
    int erased = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == -1) {
            erased++;
        } else {
            fixedCount[s[i]]++;
        }
    }
    vector<vector<int>> comb(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i <= n; i++) {
        comb[i][0] = 1;
        comb[i][i] = 1;
        for (int j = 1; j < i; j++) {
            comb[i][j] = (comb[i - 1][j - 1] + comb[i - 1][j]) % MOD;
        }
    }
    vector<vector<int>> dp(n + 1, vector<int>(total + 1, 0));
    vector<vector<int>> ndp(n + 1, vector<int>(total + 1, 0));
    dp[0][0] = 1;
    int fixedCum = 0;
    for (int v = 0; v < n; v++) {
        for (int i = 0; i <= n; i++) {
            fill(ndp[i].begin(), ndp[i].end(), 0);
        }
        for (int K = 0; K <= n; K++) {
            for (int S = 0; S <= total; S++) {
                int cur = dp[K][S];
                if (cur == 0) {
                    continue;
                }
                int erasedUsed = K - fixedCum;
                if (erasedUsed < 0 || erasedUsed > erased) {
                    continue;
                }
                int remErased = erased - erasedUsed;
                for (int x = 0; x <= remErased; x++) {
                    int newK = K + fixedCount[v] + x;
                    if (newK > n) {
                        continue;
                    }
                    int newS = S + v * (fixedCount[v] + x);
                    if (newS > total) {
                        continue;
                    }
                    if (newK < n && newS < newK * (newK - 1) / 2) {
                        continue;
                    }
                    int rest = n - newK;
                    if (newS + rest * (v + 1) > total) {
                        continue;
                    }
                    if (newS + rest * (n - 1) < total) {
                        continue;
                    }
                    ndp[newK][newS] = (ndp[newK][newS] + (long long)cur * comb[remErased][x]) % MOD;
                }
            }
        }
        dp.swap(ndp);
        fixedCum += fixedCount[v];
    }
    return dp[n][total];
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string s_count_temp;
        getline(cin, s_count_temp);

        int s_count = stoi(ltrim(rtrim(s_count_temp)));

        string s_temp_temp;
        getline(cin, s_temp_temp);

        vector<string> s_temp = split(rtrim(s_temp_temp));

        vector<int> s(s_count);

        for (int i = 0; i < s_count; i++) {
            int s_item = stoi(s_temp[i]);

            s[i] = s_item;
        }

        int result = countScorecards(s);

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
