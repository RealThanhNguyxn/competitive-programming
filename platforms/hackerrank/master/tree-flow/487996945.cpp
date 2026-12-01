#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'treeFlow' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY tree
 */

long long treeFlow(int n, vector<vector<int>> tree) {
    vector<vector<pair<int, long long>>> adj(n);
    for (size_t i = 0; i < tree.size(); i++) {
        int u = tree[i][0] - 1;
        int v = tree[i][1] - 1;
        long long w = tree[i][2];
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    auto distSum = [&](int src) {
        vector<long long> dist(n, -1);
        vector<int> stack;
        stack.push_back(src);
        dist[src] = 0;
        long long sum = 0;
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            sum += dist[u];
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                if (dist[v] == -1) {
                    dist[v] = dist[u] + adj[u][i].second;
                    stack.push_back(v);
                }
            }
        }
        return sum;
    };
    long long d1 = distSum(0);
    long long dn = distSum(n - 1);
    return min(d1, dn);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> tree(n - 1);

    for (int i = 0; i < n - 1; i++) {
        tree[i].resize(3);

        string tree_row_temp_temp;
        getline(cin, tree_row_temp_temp);

        vector<string> tree_row_temp = split(rtrim(tree_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int tree_row_item = stoi(tree_row_temp[j]);

            tree[i][j] = tree_row_item;
        }
    }

    long long result = treeFlow(n, tree);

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
