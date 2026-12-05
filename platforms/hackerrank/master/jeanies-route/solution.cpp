#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

// Complete the jeanisRoute function below.
int jeanisRoute(vector<int> k, vector<vector<int>> roads) {
    int maxNode = 0;
    for (int i = 0; i < (int) k.size(); i++) {
        maxNode = max(maxNode, k[i]);
    }
    for (int i = 0; i < (int) roads.size(); i++) {
        maxNode = max(maxNode, max(roads[i][0], roads[i][1]));
    }
    vector<vector<pair<int, int>>> adjacency(maxNode + 1);
    for (int i = 0; i < (int) roads.size(); i++) {
        int u = roads[i][0];
        int v = roads[i][1];
        int d = roads[i][2];
        adjacency[u].push_back(make_pair(v, d));
        adjacency[v].push_back(make_pair(u, d));
    }
    vector<bool> isDelivery(maxNode + 1, false);
    for (int i = 0; i < (int) k.size(); i++) {
        isDelivery[k[i]] = true;
    }
    int totalDelivery = k.size();
    int root = k[0];
    vector<int> parent(maxNode + 1, 0);
    vector<int> parentEdge(maxNode + 1, 0);
    vector<int> order;
    order.reserve(maxNode);
    vector<int> pending;
    pending.push_back(root);
    parent[root] = -1;
    while (!pending.empty()) {
        int node = pending.back();
        pending.pop_back();
        order.push_back(node);
        for (int i = 0; i < (int) adjacency[node].size(); i++) {
            int neighbor = adjacency[node][i].first;
            if (neighbor != parent[node]) {
                parent[neighbor] = node;
                parentEdge[neighbor] = adjacency[node][i].second;
                pending.push_back(neighbor);
            }
        }
    }
    vector<int> subtreeCount(maxNode + 1, 0);
    for (int i = 1; i <= maxNode; i++) {
        if (isDelivery[i]) {
            subtreeCount[i] = 1;
        }
    }
    long long subtreeSum = 0;
    for (int i = (int) order.size() - 1; i >= 0; i--) {
        int node = order[i];
        if (parent[node] > 0) {
            if (subtreeCount[node] > 0 && subtreeCount[node] < totalDelivery) {
                subtreeSum += parentEdge[node];
            }
            subtreeCount[parent[node]] += subtreeCount[node];
        }
    }
    int startNode = k[0];
    long long diameter = 0;
    for (int pass = 0; pass < 2; pass++) {
        vector<long long> dist(maxNode + 1, -1);
        vector<int> pending2;
        pending2.push_back(startNode);
        dist[startNode] = 0;
        int farthest = startNode;
        while (!pending2.empty()) {
            int node = pending2.back();
            pending2.pop_back();
            if (isDelivery[node] && dist[node] > dist[farthest]) {
                farthest = node;
            }
            for (int i = 0; i < (int) adjacency[node].size(); i++) {
                int neighbor = adjacency[node][i].first;
                if (dist[neighbor] == -1) {
                    dist[neighbor] = dist[node] + adjacency[node][i].second;
                    pending2.push_back(neighbor);
                }
            }
        }
        diameter = dist[farthest];
        startNode = farthest;
    }
    long long answer = 2 * subtreeSum - diameter;
    return (int) answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string nk_temp;
    getline(cin, nk_temp);

    vector<string> nk = split_string(nk_temp);

    int n = stoi(nk[0]);

    int k = stoi(nk[1]);

    vector<int> city(k);

    string city_temp_temp;
    getline(cin, city_temp_temp);

    vector<string> city_temp = split_string(city_temp_temp);

    for (int city_itr = 0; city_itr < k; city_itr++) {
        int city_item = stoi(city_temp[city_itr]);

        city[city_itr] = city_item;
    }

    vector<vector<int>> roads(n-1);
    for (int roads_row_itr = 0; roads_row_itr < n-1; roads_row_itr++) {
        roads[roads_row_itr].resize(3);

        for (int roads_column_itr = 0; roads_column_itr < 3; roads_column_itr++) {
            cin >> roads[roads_row_itr][roads_column_itr];
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int result = jeanisRoute(city, roads);

    fout << result << "\n";

    fout.close();

    return 0;
}

vector<string> split_string(string input_string) {
    string::iterator new_end = unique(input_string.begin(), input_string.end(), [] (const char &x, const char &y) {
        return x == y and x == ' ';
    });

    input_string.erase(new_end, input_string.end());

    while (input_string[input_string.length() - 1] == ' ') {
        input_string.pop_back();
    }

    vector<string> splits;
    char delimiter = ' ';

    size_t i = 0;
    size_t pos = input_string.find(delimiter);

    while (pos != string::npos) {
        splits.push_back(input_string.substr(i, pos - i));

        i = pos + 1;
        pos = input_string.find(delimiter, i);
    }

    splits.push_back(input_string.substr(i, min(pos, input_string.length()) - i + 1));

    return splits;
}
