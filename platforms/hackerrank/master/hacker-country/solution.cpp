#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'hackerCountry' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts 2D_INTEGER_ARRAY tolls as parameter.
 */

string hackerCountry(vector<vector<int>> tolls) {
    int n = (int)tolls.size();
    const int INF = 1000000000;
    vector<vector<int>> dp(n + 1, vector<int>(n, INF));
    for (int v = 0; v < n; v++) {
        dp[0][v] = 0;
    }
    for (int k = 0; k < n; k++) {
        for (int v = 0; v < n; v++) {
            int best = INF;
            for (int u = 0; u < n; u++) {
                if (u == v) {
                    continue;
                }
                int cand = dp[k][u] + tolls[u][v];
                if (cand < best) {
                    best = cand;
                }
            }
            dp[k + 1][v] = best;
        }
    }
    long long bestNum = 0;
    long long bestDen = 1;
    bool first = true;
    for (int v = 0; v < n; v++) {
        long long vNum = 0;
        long long vDen = 1;
        bool vFirst = true;
        for (int k = 0; k < n; k++) {
            long long num = (long long)dp[n][v] - dp[k][v];
            long long den = n - k;
            if (vFirst || num * vDen > vNum * den) {
                vNum = num;
                vDen = den;
                vFirst = false;
            }
        }
        if (first || vNum * bestDen < bestNum * vDen) {
            bestNum = vNum;
            bestDen = vDen;
            first = false;
        }
    }
    long long a = bestNum;
    long long b = bestDen;
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    bestNum /= a;
    bestDen /= a;
    return to_string(bestNum) + "/" + to_string(bestDen);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> tolls(n);

    for (int i = 0; i < n; i++) {
        tolls[i].resize(n);

        string tolls_row_temp_temp;
        getline(cin, tolls_row_temp_temp);

        vector<string> tolls_row_temp = split(rtrim(tolls_row_temp_temp));

        for (int j = 0; j < n; j++) {
            int tolls_row_item = stoi(tolls_row_temp[j]);

            tolls[i][j] = tolls_row_item;
        }
    }

    string result = hackerCountry(tolls);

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
