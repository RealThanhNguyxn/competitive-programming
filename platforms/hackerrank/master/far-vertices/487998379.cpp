#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'farVertices' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER k
 *  3. 2D_INTEGER_ARRAY edges
 */

int farVertices(int n, int k, vector<vector<int>> edges) {
    vector<vector<int>> adj(n + 1);
    for (size_t i = 0; i < edges.size(); i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int r = k / 2;
    int best = 0;
    vector<int> dist(n + 1);
    vector<int> branchId(n + 1);
    vector<int> stack;
    for (int c = 1; c <= n; c++) {
        for (int i = 1; i <= n; i++) {
            dist[i] = -1;
            branchId[i] = -1;
        }
        dist[c] = 0;
        stack.clear();
        stack.push_back(c);
        for (size_t i = 0; i < stack.size(); i++) {
            int u = stack[i];
            for (size_t j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j];
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    if (u == c) {
                        branchId[v] = v;
                    } else {
                        branchId[v] = branchId[u];
                    }
                    stack.push_back(v);
                }
            }
        }
        int cnt = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] <= r) {
                cnt++;
            }
        }
        if (k % 2 == 1) {
            int bestBranch = 0;
            for (size_t j = 0; j < adj[c].size(); j++) {
                int nb = adj[c][j];
                int bcnt = 0;
                for (int i = 1; i <= n; i++) {
                    if (dist[i] == r + 1 && branchId[i] == nb) {
                        bcnt++;
                    }
                }
                if (bcnt > bestBranch) {
                    bestBranch = bcnt;
                }
            }
            cnt += bestBranch;
        }
        if (cnt > best) {
            best = cnt;
        }
    }
    return n - best;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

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

    int result = farVertices(n, k, edges);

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
