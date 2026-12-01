#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'crabGraphs' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER t
 *  3. 2D_INTEGER_ARRAY graph
 */

int crabGraphs(int n, int t, vector<vector<int>> graph) {
    int source = 0;
    int sink = 2 * n + 1;
    int nodeCount = 2 * n + 2;
    vector<vector<int>> capacity(nodeCount, vector<int>(nodeCount, 0));
    for (int i = 1; i <= n; i++) {
        capacity[source][i] = t;
        capacity[n + i][sink] = 1;
    }
    for (int i = 0; i < (int) graph.size(); i++) {
        int u = graph[i][0];
        int v = graph[i][1];
        capacity[u][n + v] = 1;
        capacity[v][n + u] = 1;
    }
    int flow = 0;
    while (true) {
        vector<int> parent(nodeCount, -1);
        queue<int> q;
        parent[source] = source;
        q.push(source);
        while (!q.empty() && parent[sink] == -1) {
            int node = q.front();
            q.pop();
            for (int next = 0; next < nodeCount; next++) {
                if (parent[next] == -1 && capacity[node][next] > 0) {
                    parent[next] = node;
                    q.push(next);
                }
            }
        }
        if (parent[sink] == -1) {
            break;
        }
        int augment = 1000000000;
        int node = sink;
        while (node != source) {
            augment = min(augment, capacity[parent[node]][node]);
            node = parent[node];
        }
        node = sink;
        while (node != source) {
            capacity[parent[node]][node] -= augment;
            capacity[node][parent[node]] += augment;
            node = parent[node];
        }
        flow += augment;
    }
    return flow;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string c_temp;
    getline(cin, c_temp);

    int c = stoi(ltrim(rtrim(c_temp)));

    for (int c_itr = 0; c_itr < c; c_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int t = stoi(first_multiple_input[1]);

        int m = stoi(first_multiple_input[2]);

        vector<vector<int>> graph(m);

        for (int i = 0; i < m; i++) {
            graph[i].resize(2);

            string graph_row_temp_temp;
            getline(cin, graph_row_temp_temp);

            vector<string> graph_row_temp = split(rtrim(graph_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int graph_row_item = stoi(graph_row_temp[j]);

                graph[i][j] = graph_row_item;
            }
        }

        int result = crabGraphs(n, t, graph);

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
