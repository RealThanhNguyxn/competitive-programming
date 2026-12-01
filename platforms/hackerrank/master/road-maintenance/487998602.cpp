#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'roadMaintenance' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 *  3. 2D_INTEGER_ARRAY edges
 */

int roadMaintenance(int n, int m, vector<vector<int>> edges) {
    const int MOD = 1000000007;
    int M = m;
    int PMAX = 2 * M + 2;
    vector<vector<int>> adj(n + 1);
    for (size_t i = 0; i < edges.size(); i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<vector<long long>> W(PMAX + 1, vector<long long>(M + 1, 0));
    W[0][0] = 1;
    for (int p = 1; p <= PMAX; p++) {
        for (int t = 0; t <= M; t++) {
            long long val = 0;
            if (t >= 1) {
                val += W[p - 1][t - 1];
                if (p >= 2) {
                    val += (long long)(p - 1) * W[p - 2][t - 1];
                }
            }
            W[p][t] = val % MOD;
        }
    }
    vector<int> parent(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    stack.push_back(1);
    parent[1] = -1;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (v != parent[u]) {
                parent[v] = u;
                stack.push_back(v);
            }
        }
    }
    vector<vector<int>> down(n + 1, vector<int>(M + 1, 0));
    vector<vector<int>> up(n + 1, vector<int>(M + 1, 0));
    vector<vector<long long>> dp(M + 1, vector<long long>(PMAX + 1, 0));
    vector<vector<long long>> ndp(M + 1, vector<long long>(PMAX + 1, 0));
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        for (int k = 0; k <= M; k++) {
            for (int p = 0; p <= PMAX; p++) {
                dp[k][p] = 0;
            }
        }
        dp[0][0] = 1;
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (v == parent[u]) {
                continue;
            }
            for (int k = 0; k <= M; k++) {
                for (int p = 0; p <= PMAX; p++) {
                    ndp[k][p] = 0;
                }
            }
            for (int k1 = 0; k1 <= M; k1++) {
                for (int p = 0; p <= PMAX; p++) {
                    if (dp[k1][p] == 0) {
                        continue;
                    }
                    for (int k2 = 0; k1 + k2 <= M; k2++) {
                        if (down[v][k2] != 0) {
                            ndp[k1 + k2][p] = (ndp[k1 + k2][p] + dp[k1][p] * down[v][k2]) % MOD;
                        }
                        if (up[v][k2] != 0 && p + 1 <= PMAX) {
                            ndp[k1 + k2][p + 1] = (ndp[k1 + k2][p + 1] + dp[k1][p] * up[v][k2]) % MOD;
                        }
                    }
                }
            }
            dp = ndp;
        }
        for (int k = 0; k <= M; k++) {
            long long dval = 0;
            long long uval = 0;
            for (int k1 = 0; k1 <= k; k1++) {
                for (int p = 0; p <= PMAX; p++) {
                    if (dp[k1][p] == 0) {
                        continue;
                    }
                    dval = (dval + dp[k1][p] * W[p][k - k1]) % MOD;
                    if (p >= 1) {
                        uval = (uval + dp[k1][p] * p % MOD * W[p - 1][k - k1]) % MOD;
                    }
                }
            }
            down[u][k] = (int)dval;
            up[u][k] = (int)((dval + uval) % MOD);
        }
    }
    return down[1][M];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> edges(n - 1);

    for (int i = 0; i < n - 1; i++) {
        edges[i].resize(2);

        string edges_row_temp_temp;
        getline(cin, edges_row_temp_temp);

        vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int edges_row_item = stoi(edges_row_temp[j]);

            edges[i][j] = edges_row_item;
        }
    }

    int result = roadMaintenance(n, m, edges);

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
