#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'treeSplitting' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY edges
 *  3. INTEGER_ARRAY queries
 */

vector<int> treeSplitting(int n, vector<vector<int>> edges, vector<int> queries) {
    vector<vector<int>> adj(n + 1);
    for (size_t i = 0; i < edges.size(); i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(n + 1, 0);
    vector<int> depth(n + 1, 0);
    vector<int> tin(n + 1, 0);
    vector<int> tout(n + 1, 0);
    vector<int> subSize(n + 1, 1);
    vector<int> order;
    order.reserve(n);
    int timer = 0;
    vector<int> stack;
    stack.push_back(1);
    parent[1] = -1;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        tin[u] = ++timer;
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (v != parent[u]) {
                parent[v] = u;
                depth[v] = depth[u] + 1;
                stack.push_back(v);
            }
        }
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        for (size_t j = 0; j < adj[u].size(); j++) {
            int v = adj[u][j];
            if (v != parent[u]) {
                subSize[u] += subSize[v];
            }
        }
        tout[u] = tin[u] + subSize[u] - 1;
    }
    parent[1] = 0;
    const int LOG = 19;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++) {
        up[0][i] = parent[i];
    }
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            int mid = up[k - 1][i];
            up[k][i] = mid ? up[k - 1][mid] : 0;
        }
    }
    struct Fenwick {
        int n;
        vector<long long> bit;
        Fenwick(int n = 0) : n(n), bit(n + 2, 0) {}
        void add(int idx, long long val) {
            for (; idx <= n; idx += idx & -idx) {
                bit[idx] += val;
            }
        }
        long long sum(int idx) {
            long long s = 0;
            for (; idx > 0; idx -= idx & -idx) {
                s += bit[idx];
            }
            return s;
        }
        long long rangeSum(int l, int r) {
            return sum(r) - sum(l - 1);
        }
        void rangeAdd(int l, int r, long long val) {
            add(l, val);
            if (r + 1 <= n) {
                add(r + 1, -val);
            }
        }
        long long pointQuery(int idx) {
            return sum(idx);
        }
    };
    Fenwick bit1(n + 2);
    Fenwick bit2(n + 2);
    auto downVal = [&](int u) -> long long {
        return (long long)subSize[u] + bit1.rangeSum(tin[u], tout[u]);
    };
    auto findTop = [&](int v) {
        int cur = v;
        for (int k = LOG - 1; k >= 0; k--) {
            int a = up[k][cur];
            if (a != 0) {
                long long removedOnPath = bit2.pointQuery(tin[cur]);
                if (parent[a] != 0) {
                    removedOnPath -= bit2.pointQuery(tin[parent[a]]);
                }
                if (removedOnPath == 0) {
                    cur = a;
                }
            }
        }
        return cur;
    };
    vector<int> ans;
    ans.reserve(queries.size());
    int lastAns = 0;
    for (size_t qi = 0; qi < queries.size(); qi++) {
        int v = lastAns ^ queries[qi];
        int top = findTop(v);
        long long compSize = downVal(top);
        ans.push_back((int)compSize);
        lastAns = (int)compSize;
        long long downV = downVal(v);
        bit1.add(tin[v], -downV);
        if (parent[top] != 0) {
            bit1.add(tin[parent[top]], downV);
        }
        bit2.rangeAdd(tin[v], tout[v], 1);
    }
    return ans;

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> edges(n - 1);

    for (int i = 0; i < n - 1; i++) {
        edges[i].resize(2);

        string edges_row_temp_temp;
        getline(cin, edges_row_temp_temp);

        vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int edges_row_item = stoi(edges_row_temp[j]);

            edges[i][j] = edges_row_item;
        }
    }

    string queries_count_temp;
    getline(cin, queries_count_temp);

    int queries_count = stoi(ltrim(rtrim(queries_count_temp)));

    vector<int> queries(queries_count);

    for (int i = 0; i < queries_count; i++) {
        string queries_item_temp;
        getline(cin, queries_item_temp);

        int queries_item = stoi(ltrim(rtrim(queries_item_temp)));

        queries[i] = queries_item;
    }

    vector<int> result = treeSplitting(n, edges, queries);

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
