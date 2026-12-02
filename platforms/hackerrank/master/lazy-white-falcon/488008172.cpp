#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY tree
 *  2. 2D_INTEGER_ARRAY queries
 */

vector<int> solve(vector<vector<int>> tree, vector<vector<int>> queries) {
    int n = tree.size() + 1;
    vector<vector<int>> adj(n);
    for (int i = 0; i < (int)tree.size(); i++) {
        int u = tree[i][0];
        int v = tree[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int LOG = 1;
    while ((1 << LOG) <= n) {
        LOG++;
    }
    vector<vector<int>> up(LOG, vector<int>(n, -1));
    vector<int> depth(n, 0);
    vector<int> tin(n, 0);
    vector<int> tout(n, 0);
    int timer = 0;
    vector<pair<int, int>> stack;
    stack.push_back(make_pair(0, 0));
    up[0][0] = 0;
    vector<int> parent(n, -1);
    parent[0] = 0;
    while (!stack.empty()) {
        pair<int, int> cur = stack.back();
        stack.pop_back();
        int node = cur.first;
        int state = cur.second;
        if (state == 0) {
            tin[node] = timer;
            timer++;
            stack.push_back(make_pair(node, 1));
            for (int i = (int)adj[node].size() - 1; i >= 0; i--) {
                int nb = adj[node][i];
                if (nb == parent[node]) {
                    continue;
                }
                parent[nb] = node;
                depth[nb] = depth[node] + 1;
                up[0][nb] = node;
                stack.push_back(make_pair(nb, 0));
            }
        } else {
            tout[node] = timer - 1;
        }
    }
    for (int j = 1; j < LOG; j++) {
        for (int i = 0; i < n; i++) {
            up[j][i] = up[j - 1][up[j - 1][i]];
        }
    }
    function<int(int, int)> lca = [&](int u, int v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        int diff = depth[u] - depth[v];
        for (int j = 0; j < LOG; j++) {
            if (diff & (1 << j)) {
                u = up[j][u];
            }
        }
        if (u == v) {
            return u;
        }
        for (int j = LOG - 1; j >= 0; j--) {
            if (up[j][u] != up[j][v]) {
                u = up[j][u];
                v = up[j][v];
            }
        }
        return up[0][u];
    };
    vector<long long> bit(n + 2, 0);
    function<void(int, long long)> bitAdd = [&](int idx, long long val) {
        idx = idx + 1;
        while (idx < (int)bit.size()) {
            bit[idx] += val;
            idx += idx & (-idx);
        }
    };
    function<long long(int)> bitSum = [&](int idx) {
        idx = idx + 1;
        long long sum = 0;
        while (idx > 0) {
            sum += bit[idx];
            idx -= idx & (-idx);
        }
        return sum;
    };
    vector<long long> val(n, 0);
    vector<int> ans;
    for (int i = 0; i < (int)queries.size(); i++) {
        int type = queries[i][0];
        if (type == 1) {
            int u = queries[i][1];
            long long x = queries[i][2];
            long long delta = x - val[u];
            val[u] = x;
            bitAdd(tin[u], delta);
            if (tout[u] + 1 < n) {
                bitAdd(tout[u] + 1, -delta);
            }
        } else {
            int u = queries[i][1];
            int v = queries[i][2];
            int w = lca(u, v);
            long long su = bitSum(tin[u]);
            long long sv = bitSum(tin[v]);
            long long sw = bitSum(tin[w]);
            long long res = su + sv - 2 * sw + val[w];
            ans.push_back((int)res);
        }
    }
    return ans;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);

    vector<vector<int>> tree(n - 1);

    for (int i = 0; i < n - 1; i++) {
        tree[i].resize(2);

        string tree_row_temp_temp;
        getline(cin, tree_row_temp_temp);

        vector<string> tree_row_temp = split(rtrim(tree_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int tree_row_item = stoi(tree_row_temp[j]);

            tree[i][j] = tree_row_item;
        }
    }

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(3);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<int> result = solve(tree, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }

    fout << "\n";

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
