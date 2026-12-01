#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'roadsInHackerland' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY roads
 */

string roadsInHackerland(int n, vector<vector<int>> roads) {
    int m = roads.size();
    vector<tuple<int, int, int>> edges;
    for (int i = 0; i < m; i++) {
        edges.push_back(make_tuple(roads[i][2], roads[i][0], roads[i][1]));
    }
    sort(edges.begin(), edges.end());
    vector<int> parent(n + 1);
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }
    vector<vector<pair<int, int>>> adjacency(n + 1);
    int maxC = 0;
    int taken = 0;
    for (int i = 0; i < m && taken < n - 1; i++) {
        int c = get<0>(edges[i]);
        int u = get<1>(edges[i]);
        int v = get<2>(edges[i]);
        int rootU = u;
        while (parent[rootU] != rootU) {
            rootU = parent[rootU];
        }
        int currentU = u;
        while (parent[currentU] != rootU) {
            int nextU = parent[currentU];
            parent[currentU] = rootU;
            currentU = nextU;
        }
        int rootV = v;
        while (parent[rootV] != rootV) {
            rootV = parent[rootV];
        }
        int currentV = v;
        while (parent[currentV] != rootV) {
            int nextV = parent[currentV];
            parent[currentV] = rootV;
            currentV = nextV;
        }
        if (rootU != rootV) {
            parent[rootU] = rootV;
            adjacency[u].push_back(make_pair(v, c));
            adjacency[v].push_back(make_pair(u, c));
            maxC = max(maxC, c);
            taken++;
        }
    }
    vector<int> treeParent(n + 1, 0);
    vector<int> parentEdge(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> pending;
    pending.push_back(1);
    treeParent[1] = -1;
    while (!pending.empty()) {
        int node = pending.back();
        pending.pop_back();
        order.push_back(node);
        for (int i = 0; i < (int) adjacency[node].size(); i++) {
            int neighbor = adjacency[node][i].first;
            if (neighbor != treeParent[node]) {
                treeParent[neighbor] = node;
                parentEdge[neighbor] = adjacency[node][i].second;
                pending.push_back(neighbor);
            }
        }
    }
    vector<long long> subtreeSize(n + 1, 1);
    vector<long long> bits(maxC + 100, 0);
    for (int i = (int) order.size() - 1; i >= 0; i--) {
        int node = order[i];
        if (treeParent[node] > 0) {
            long long pairs = subtreeSize[node] * (n - subtreeSize[node]);
            bits[parentEdge[node]] += pairs;
            subtreeSize[treeParent[node]] += subtreeSize[node];
        }
    }
    for (int i = 0; i + 1 < (int) bits.size(); i++) {
        bits[i + 1] += bits[i] / 2;
        bits[i] %= 2;
    }
    int highest = (int) bits.size() - 1;
    while (highest > 0 && bits[highest] == 0) {
        highest--;
    }
    string answer;
    for (int i = highest; i >= 0; i--) {
        answer.push_back(bits[i] ? '1' : '0');
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> roads(m);

    for (int i = 0; i < m; i++) {
        roads[i].resize(3);

        string roads_row_temp_temp;
        getline(cin, roads_row_temp_temp);

        vector<string> roads_row_temp = split(rtrim(roads_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int roads_row_item = stoi(roads_row_temp[j]);

            roads[i][j] = roads_row_item;
        }
    }

    string result = roadsInHackerland(n, roads);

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
