#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'beautifulPath' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY edges
 *  2. INTEGER A
 *  3. INTEGER B
 */

int beautifulPath(vector<vector<int>> edges, int A, int B) {
    int maxNode = max(A, B);
    for (int i = 0; i < (int) edges.size(); i++) {
        maxNode = max(maxNode, max(edges[i][0], edges[i][1]));
    }
    vector<vector<pair<int, int>>> adjacency(maxNode + 1);
    for (int i = 0; i < (int) edges.size(); i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        int c = edges[i][2];
        adjacency[u].push_back(make_pair(v, c));
        adjacency[v].push_back(make_pair(u, c));
    }
    vector<vector<bool>> visited(maxNode + 1, vector<bool>(1024, false));
    queue<pair<int, int>> q;
    visited[A][0] = true;
    q.push(make_pair(A, 0));
    while (!q.empty()) {
        pair<int, int> current = q.front();
        q.pop();
        int node = current.first;
        int mask = current.second;
        for (int i = 0; i < (int) adjacency[node].size(); i++) {
            int neighbor = adjacency[node][i].first;
            int nextMask = mask | adjacency[node][i].second;
            if (!visited[neighbor][nextMask]) {
                visited[neighbor][nextMask] = true;
                q.push(make_pair(neighbor, nextMask));
            }
        }
    }
    for (int mask = 0; mask < 1024; mask++) {
        if (visited[B][mask]) {
            return mask;
        }
    }
    return -1;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> edges(m);

    for (int i = 0; i < m; i++) {
        edges[i].resize(3);

        string edges_row_temp_temp;
        getline(cin, edges_row_temp_temp);

        vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int edges_row_item = stoi(edges_row_temp[j]);

            edges[i][j] = edges_row_item;
        }
    }

    string second_multiple_input_temp;
    getline(cin, second_multiple_input_temp);

    vector<string> second_multiple_input = split(rtrim(second_multiple_input_temp));

    int A = stoi(second_multiple_input[0]);

    int B = stoi(second_multiple_input[1]);

    int result = beautifulPath(edges, A, B);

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
