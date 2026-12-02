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
 *  2. INTEGER_ARRAY color
 *  3. INTEGER_ARRAY s
 */

vector<int> solve(vector<vector<int>> tree, vector<int> color, vector<int> s, int r) {
    int n = color.size();
    vector<int> ans(s.size(), 0);
    if (n == 0) {
        return ans;
    }
    vector<vector<int>> adj(n);
    for (int i = 0; i < (int)tree.size(); i++) {
        int u = tree[i][0] - 1;
        int v = tree[i][1] - 1;
        if (u >= 0 && u < n && v >= 0 && v < n) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }
    int root = r - 1;
    if (root < 0 || root >= n) {
        root = 0;
    }
    vector<int> tin(n, 0);
    vector<int> tout(n, 0);
    vector<int> euler(n, 0);
    int timer = 0;
    vector<int> parent(n, -1);
    vector<pair<int, int>> stack;
    stack.push_back(make_pair(root, 0));
    parent[root] = root;
    while (!stack.empty()) {
        pair<int, int> cur = stack.back();
        stack.pop_back();
        int node = cur.first;
        int state = cur.second;
        if (state == 0) {
            tin[node] = timer;
            euler[timer] = color[node];
            timer++;
            stack.push_back(make_pair(node, 1));
            for (int i = (int)adj[node].size() - 1; i >= 0; i--) {
                int nb = adj[node][i];
                if (nb == parent[node]) {
                    continue;
                }
                parent[nb] = node;
                stack.push_back(make_pair(nb, 0));
            }
        } else {
            tout[node] = timer - 1;
        }
    }
    vector<int> vals = euler;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<int> comp(n);
    for (int i = 0; i < n; i++) {
        comp[i] = lower_bound(vals.begin(), vals.end(), euler[i]) - vals.begin();
    }
    struct Query {
        int l;
        int r;
        int id;
    };
    vector<Query> queries;
    for (int i = 0; i < (int)s.size(); i++) {
        int node = s[i] - 1;
        Query qq;
        qq.l = tin[node];
        qq.r = tout[node];
        qq.id = i;
        queries.push_back(qq);
    }
    sort(queries.begin(), queries.end(), [&](const Query &a, const Query &b) {
        return a.r < b.r;
    });
    vector<int> bit(n + 2, 0);
    function<void(int, int)> bitAdd = [&](int idx, int val) {
        idx = idx + 1;
        while (idx < (int)bit.size()) {
            bit[idx] += val;
            idx += idx & (-idx);
        }
    };
    function<int(int)> bitSum = [&](int idx) {
        if (idx < 0) {
            return 0;
        }
        idx = idx + 1;
        int sum = 0;
        while (idx > 0) {
            sum += bit[idx];
            idx -= idx & (-idx);
        }
        return sum;
    };
    vector<int> last(vals.size(), -1);
    int curR = -1;
    for (int i = 0; i < (int)queries.size(); i++) {
        while (curR < queries[i].r) {
            curR++;
            int c = comp[curR];
            if (last[c] != -1) {
                bitAdd(last[c], -1);
            }
            bitAdd(curR, 1);
            last[c] = curR;
        }
        ans[queries[i].id] = bitSum(queries[i].r) - bitSum(queries[i].l - 1);
    }
    return ans;}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int r = stoi(first_multiple_input[2]);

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

    vector<int> color(n);

    for (int i = 0; i < n; i++) {
        string color_item_temp;
        getline(cin, color_item_temp);

        int color_item = stoi(ltrim(rtrim(color_item_temp)));

        color[i] = color_item;
    }

    vector<int> s(m);

    for (int i = 0; i < m; i++) {
        string s_item_temp;
        getline(cin, s_item_temp);

        int s_item = stoi(ltrim(rtrim(s_item_temp)));

        s[i] = s_item;
    }
    vector<int> result = solve(tree, color, s, r);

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
