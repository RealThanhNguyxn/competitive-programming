#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'countPaths' function below.
 *
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY edges
 */

void countPaths(int n, vector<vector<int>> edges) {
    const long long MOD = 1000000000LL;
    vector<vector<int>> adj(n + 1);
    vector<vector<int>> radj(n + 1);
    for (size_t i = 0; i < edges.size(); i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        radj[v].push_back(u);
    }
    vector<char> fromStart(n + 1, 0);
    vector<int> stack;
    stack.push_back(1);
    fromStart[1] = 1;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (!fromStart[v]) {
                fromStart[v] = 1;
                stack.push_back(v);
            }
        }
    }
    vector<char> toEnd(n + 1, 0);
    stack.push_back(n);
    toEnd[n] = 1;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        for (size_t i = 0; i < radj[u].size(); i++) {
            int v = radj[u][i];
            if (!toEnd[v]) {
                toEnd[v] = 1;
                stack.push_back(v);
            }
        }
    }
    if (!fromStart[n]) {
        cout << 0 << "\n";
        return;
    }
    vector<char> relevant(n + 1, 0);
    int relevantCount = 0;
    for (int i = 1; i <= n; i++) {
        if (fromStart[i] && toEnd[i]) {
            relevant[i] = 1;
            relevantCount++;
        }
    }
    vector<int> indegree(n + 1, 0);
    for (size_t i = 0; i < edges.size(); i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        if (relevant[u] && relevant[v]) {
            indegree[v]++;
        }
    }
    vector<long long> dp(n + 1, 0);
    dp[1] = 1;
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (relevant[i] && indegree[i] == 0) {
            q.push(i);
        }
    }
    int processed = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        processed++;
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (!relevant[v]) {
                continue;
            }
            dp[v] = (dp[v] + dp[u]) % MOD;
            indegree[v]--;
            if (indegree[v] == 0) {
                q.push(v);
            }
        }
    }
    if (processed < relevantCount) {
        cout << "INFINITE PATHS" << "\n";
        return;
    }
    cout << dp[n] % MOD << "\n";
}

int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int nodes = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> edges(m);

    for (int i = 0; i < m; i++) {
        edges[i].resize(2);

        string edges_row_temp_temp;
        getline(cin, edges_row_temp_temp);

        vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int edges_row_item = stoi(edges_row_temp[j]);

            edges[i][j] = edges_row_item;
        }
    }

    countPaths(nodes, edges);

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
