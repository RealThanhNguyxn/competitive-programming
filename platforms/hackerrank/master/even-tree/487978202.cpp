#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'evenForest' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER t_nodes
 *  2. INTEGER t_edges
 *  3. INTEGER_ARRAY t_from
 *  4. INTEGER_ARRAY t_to
 */

int evenForest(int t_nodes, int t_edges, vector<int> t_from, vector<int> t_to) {
    vector<vector<int>> adjacency(t_nodes + 1);
    for (int i = 0; i < t_edges; i++) {
        int u = t_from[i];
        int v = t_to[i];
        adjacency[u].push_back(v);
        adjacency[v].push_back(u);
    }
    vector<int> parent(t_nodes + 1, 0);
    vector<int> order;
    order.reserve(t_nodes);
    vector<int> stack;
    stack.push_back(1);
    parent[1] = -1;
    while (!stack.empty()) {
        int node = stack.back();
        stack.pop_back();
        order.push_back(node);
        for (int i = 0; i < (int) adjacency[node].size(); i++) {
            int neighbor = adjacency[node][i];
            if (neighbor != parent[node]) {
                parent[neighbor] = node;
                stack.push_back(neighbor);
            }
        }
    }
    vector<int> subtree(t_nodes + 1, 1);
    for (int i = t_nodes - 1; i >= 0; i--) {
        int node = order[i];
        if (parent[node] > 0) {
            subtree[parent[node]] += subtree[node];
        }
    }
    int answer = 0;
    for (int i = 2; i <= t_nodes; i++) {
        if (subtree[i] % 2 == 0) {
            answer++;
        }
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_nodes_edges_temp;
    getline(cin, t_nodes_edges_temp);

    vector<string> t_nodes_edges = split(rtrim(t_nodes_edges_temp));

    int t_nodes = stoi(t_nodes_edges[0]);
    int t_edges = stoi(t_nodes_edges[1]);

    vector<int> t_from(t_edges);
    vector<int> t_to(t_edges);

    for (int i = 0; i < t_edges; i++) {
        string t_from_to_temp;
        getline(cin, t_from_to_temp);

        vector<string> t_from_to = split(rtrim(t_from_to_temp));

        int t_from_temp = stoi(t_from_to[0]);
        int t_to_temp = stoi(t_from_to[1]);

        t_from[i] = t_from_temp;
        t_to[i] = t_to_temp;
    }

    int res = evenForest(t_nodes, t_edges, t_from, t_to);

    fout << res << "\n";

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
