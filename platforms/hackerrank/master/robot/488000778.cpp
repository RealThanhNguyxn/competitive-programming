#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'robot' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts 2D_INTEGER_ARRAY vp as parameter.
 */

long robot(vector<vector<int>> vp) {
    int n = (int)vp.size();
    if (n == 0) {
        return 0;
    }
    vector<long long> V(n + 1);
    vector<long long> P(n + 1);
    long long total = 0;
    for (int i = 1; i <= n; i++) {
        V[i] = vp[i - 1][0];
        P[i] = vp[i - 1][1];
        total += V[i];
    }
    if (n == 1) {
        return (long)V[1];
    }
    const long long INF = (long long)4e18;
    vector<long long> dp(n + 1, INF);
    priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;
    if (P[1] >= 1) {
        dp[1] = V[1];
        pq.push({dp[1], 1 + P[1]});
    }
    for (int i = 2; i <= n - 1; i++) {
        while (!pq.empty() && pq.top().second < i) {
            pq.pop();
        }
        if (!pq.empty() && P[i] >= 1) {
            dp[i] = V[i] + pq.top().first;
            pq.push({dp[i], (long long)i + P[i]});
        }
    }
    long long best = INF;
    for (int i = 1; i <= n - 1; i++) {
        if (dp[i] != INF && (long long)i + P[i] >= n) {
            if (dp[i] < best) {
                best = dp[i];
            }
        }
    }
    return (long)(total - best);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> vp(n);

    for (int i = 0; i < n; i++) {
        vp[i].resize(2);

        string vp_row_temp_temp;
        getline(cin, vp_row_temp_temp);

        vector<string> vp_row_temp = split(rtrim(vp_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int vp_row_item = stoi(vp_row_temp[j]);

            vp[i][j] = vp_row_item;
        }
    }

    long result = robot(vp);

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
