#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'tripartiteMatching' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY g1
 *  3. 2D_INTEGER_ARRAY g2
 *  4. 2D_INTEGER_ARRAY g3
 */

int tripartiteMatching(int n, vector<vector<int>> g1, vector<vector<int>> g2, vector<vector<int>> g3) {
    vector<vector<int>> adj1(n);
    vector<vector<int>> adj2(n);
    vector<vector<int>> adj3(n);
    for (size_t i = 0; i < g1.size(); i++) {
        int u = g1[i][0] - 1;
        int v = g1[i][1] - 1;
        adj1[u].push_back(v);
        adj1[v].push_back(u);
    }
    for (size_t i = 0; i < g2.size(); i++) {
        int u = g2[i][0] - 1;
        int v = g2[i][1] - 1;
        adj2[u].push_back(v);
        adj2[v].push_back(u);
    }
    for (size_t i = 0; i < g3.size(); i++) {
        int u = g3[i][0] - 1;
        int v = g3[i][1] - 1;
        adj3[u].push_back(v);
        adj3[v].push_back(u);
    }
    unordered_set<long long> edgeSet2;
    edgeSet2.reserve(g2.size() * 2 + 1);
    for (size_t i = 0; i < g2.size(); i++) {
        int u = g2[i][0] - 1;
        int v = g2[i][1] - 1;
        if (u > v) {
            swap(u, v);
        }
        edgeSet2.insert((long long)u * n + v);
    }
    const int THRESH = 350;
    vector<int> mark(n, 0);
    int curMark = 1;
    long long ans = 0;
    for (int a = 0; a < n; a++) {
        for (size_t i = 0; i < adj3[a].size(); i++) {
            mark[adj3[a][i]] = curMark;
        }
        for (size_t i = 0; i < adj1[a].size(); i++) {
            int b = adj1[a][i];
            if ((int)adj2[b].size() > THRESH && (int)adj3[a].size() < (int)adj2[b].size()) {
                for (size_t j = 0; j < adj3[a].size(); j++) {
                    int c = adj3[a][j];
                    int u = min(b, c);
                    int v = max(b, c);
                    if (edgeSet2.count((long long)u * n + v)) {
                        ans++;
                    }
                }
            } else {
                for (size_t j = 0; j < adj2[b].size(); j++) {
                    int c = adj2[b][j];
                    if (mark[c] == curMark) {
                        ans++;
                    }
                }
            }
        }
        curMark++;
    }
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string m1_temp;
    getline(cin, m1_temp);

    int m1 = stoi(ltrim(rtrim(m1_temp)));

    vector<vector<int>> g1(m1);

    for (int i = 0; i < m1; i++) {
        g1[i].resize(2);

        string g1_row_temp_temp;
        getline(cin, g1_row_temp_temp);

        vector<string> g1_row_temp = split(rtrim(g1_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int g1_row_item = stoi(g1_row_temp[j]);

            g1[i][j] = g1_row_item;
        }
    }

    string m2_temp;
    getline(cin, m2_temp);

    int m2 = stoi(ltrim(rtrim(m2_temp)));

    vector<vector<int>> g2(m2);

    for (int i = 0; i < m2; i++) {
        g2[i].resize(2);

        string g2_row_temp_temp;
        getline(cin, g2_row_temp_temp);

        vector<string> g2_row_temp = split(rtrim(g2_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int g2_row_item = stoi(g2_row_temp[j]);

            g2[i][j] = g2_row_item;
        }
    }

    string m3_temp;
    getline(cin, m3_temp);

    int m3 = stoi(ltrim(rtrim(m3_temp)));

    vector<vector<int>> g3(m3);

    for (int i = 0; i < m3; i++) {
        g3[i].resize(2);

        string g3_row_temp_temp;
        getline(cin, g3_row_temp_temp);

        vector<string> g3_row_temp = split(rtrim(g3_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int g3_row_item = stoi(g3_row_temp[j]);

            g3[i][j] = g3_row_item;
        }
    }

    int result = tripartiteMatching(n, g1, g2, g3);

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
