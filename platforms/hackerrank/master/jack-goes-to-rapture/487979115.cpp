#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'getCost' function below.
 *
 * The function accepts following parameters:
 *  1. INTEGER g_nodes
 *  2. INTEGER_ARRAY g_from
 *  3. INTEGER_ARRAY g_to
 *  4. INTEGER_ARRAY g_weight
 */

void getCost(int g_nodes, vector<int> g_from, vector<int> g_to, vector<int> g_weight) {
    vector<vector<pair<int, int>>> adjacency(g_nodes + 1);
    for (int i = 0; i < (int) g_from.size(); i++) {
        int u = g_from[i];
        int v = g_to[i];
        int w = g_weight[i];
        adjacency[u].push_back(make_pair(v, w));
        adjacency[v].push_back(make_pair(u, w));
    }
    const int INF = 1000000000;
    vector<int> best(g_nodes + 1, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    best[1] = 0;
    pq.push(make_pair(0, 1));
    while (!pq.empty()) {
        pair<int, int> current = pq.top();
        pq.pop();
        int cost = current.first;
        int node = current.second;
        if (cost != best[node]) {
            continue;
        }
        for (int i = 0; i < (int) adjacency[node].size(); i++) {
            int neighbor = adjacency[node][i].first;
            int weight = adjacency[node][i].second;
            int nextCost = max(cost, weight);
            if (nextCost < best[neighbor]) {
                best[neighbor] = nextCost;
                pq.push(make_pair(nextCost, neighbor));
            }
        }
    }
    if (best[g_nodes] == INF) {
        cout << "NO PATH EXISTS" << endl;
    } else {
        cout << best[g_nodes] << endl;
    }
}

int main()
{
    string g_nodes_edges_temp;
    getline(cin, g_nodes_edges_temp);

    vector<string> g_nodes_edges = split(rtrim(g_nodes_edges_temp));

    int g_nodes = stoi(g_nodes_edges[0]);
    int g_edges = stoi(g_nodes_edges[1]);

    vector<int> g_from(g_edges);
    vector<int> g_to(g_edges);
    vector<int> g_weight(g_edges);

    for (int i = 0; i < g_edges; i++) {
        string g_from_to_weight_temp;
        getline(cin, g_from_to_weight_temp);

        vector<string> g_from_to_weight = split(rtrim(g_from_to_weight_temp));

        int g_from_temp = stoi(g_from_to_weight[0]);
        int g_to_temp = stoi(g_from_to_weight[1]);
        int g_weight_temp = stoi(g_from_to_weight[2]);

        g_from[i] = g_from_temp;
        g_to[i] = g_to_temp;
        g_weight[i] = g_weight_temp;
    }

    getCost(g_nodes, g_from, g_to, g_weight);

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
