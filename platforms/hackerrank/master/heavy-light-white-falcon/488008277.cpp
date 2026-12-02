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
    vector<int> parent(n, -1);
    vector<int> depth(n, 0);
    vector<int> heavy(n, -1);
    vector<int> subSize(n, 1);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    stack.push_back(0);
    parent[0] = 0;
    while (!stack.empty()) {
        int node = stack.back();
        stack.pop_back();
        order.push_back(node);
        for (int i = 0; i < (int)adj[node].size(); i++) {
            int nb = adj[node][i];
            if (nb == parent[node]) {
                continue;
            }
            parent[nb] = node;
            depth[nb] = depth[node] + 1;
            stack.push_back(nb);
        }
    }
    for (int i = n - 1; i >= 0; i--) {
        int node = order[i];
        int maxSub = 0;
        for (int j = 0; j < (int)adj[node].size(); j++) {
            int nb = adj[node][j];
            if (nb == parent[node]) {
                continue;
            }
            subSize[node] += subSize[nb];
            if (subSize[nb] > maxSub) {
                maxSub = subSize[nb];
                heavy[node] = nb;
            }
        }
    }
    vector<int> head(n, 0);
    vector<int> pos(n, 0);
    int curPos = 0;
    vector<pair<int, int>> stack2;
    stack2.push_back(make_pair(0, 0));
    while (!stack2.empty()) {
        pair<int, int> cur = stack2.back();
        stack2.pop_back();
        int node = cur.first;
        int h = cur.second;
        int u = node;
        while (u != -1) {
            head[u] = h;
            pos[u] = curPos;
            curPos++;
            for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                int nb = adj[u][i];
                if (nb == parent[u] || nb == heavy[u]) {
                    continue;
                }
                stack2.push_back(make_pair(nb, nb));
            }
            u = heavy[u];
        }
    }
    int SZ = 1;
    while (SZ < n) {
        SZ = SZ * 2;
    }
    vector<int> seg(2 * SZ, 0);
    function<void(int, int)> pointUpdate = [&](int idx, int val) {
        int p = idx + SZ;
        seg[p] = val;
        p = p / 2;
        while (p >= 1) {
            seg[p] = max(seg[p * 2], seg[p * 2 + 1]);
            p = p / 2;
        }
    };
    function<int(int, int)> rangeMax = [&](int l, int r) {
        int left = l + SZ;
        int right = r + SZ;
        int res = 0;
        while (left <= right) {
            if (left % 2 == 1) {
                res = max(res, seg[left]);
                left++;
            }
            if (right % 2 == 0) {
                res = max(res, seg[right]);
                right--;
            }
            left = left / 2;
            right = right / 2;
        }
        return res;
    };
    function<int(int, int)> pathMax = [&](int u, int v) {
        int res = 0;
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) {
                swap(u, v);
            }
            res = max(res, rangeMax(pos[head[u]], pos[u]));
            u = parent[head[u]];
        }
        if (depth[u] > depth[v]) {
            swap(u, v);
        }
        res = max(res, rangeMax(pos[u], pos[v]));
        return res;
    };
    vector<int> ans;
    for (int i = 0; i < (int)queries.size(); i++) {
        int type = queries[i][0];
        if (type == 1) {
            int u = queries[i][1];
            int x = queries[i][2];
            pointUpdate(pos[u], x);
        } else {
            int u = queries[i][1];
            int v = queries[i][2];
            ans.push_back(pathMax(u, v));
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
