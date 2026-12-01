#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'travel' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY t
 *  2. 2D_INTEGER_ARRAY roads
 *  3. 2D_INTEGER_ARRAY queries
 */

vector<int> travel(vector<int> t, vector<vector<int>> roads, vector<vector<int>> queries) {
    int n = (int)t.size();
    int m = (int)roads.size();
    int q = (int)queries.size();
    vector<int> ans(q, -1);
    if (n == 0) {
        return ans;
    }
    vector<vector<int>> edges = roads;
    sort(edges.begin(), edges.end(), [](const vector<int> &a, const vector<int> &b) {
        return a[2] < b[2];
    });
    int maxNodes = 2 * n;
    vector<int> dsu(n);
    vector<int> dsuSize(n, 1);
    vector<int> compNode(n);
    for (int i = 0; i < n; i++) {
        dsu[i] = i;
        compNode[i] = i;
    }
    function<int(int)> findRoot = [&](int v) {
        int r = v;
        while (dsu[r] != r) {
            r = dsu[r];
        }
        while (dsu[v] != v) {
            int nxt = dsu[v];
            dsu[v] = r;
            v = nxt;
        }
        return r;
    };
    vector<int> nodeWeight(maxNodes, 0);
    vector<int> distinctCnt(maxNodes, 0);
    vector<unordered_set<int>*> typeSets(maxNodes, nullptr);
    for (int i = 0; i < n; i++) {
        typeSets[i] = new unordered_set<int>();
        typeSets[i]->insert(t[i]);
        distinctCnt[i] = 1;
    }
    const int LOG = 20;
    vector<vector<int>> up(LOG, vector<int>(maxNodes, -1));
    vector<vector<int>> children(maxNodes);
    int nodeCnt = n;
    for (int e = 0; e < m; e++) {
        int x = edges[e][0] - 1;
        int y = edges[e][1] - 1;
        int u = edges[e][2];
        int rx = findRoot(x);
        int ry = findRoot(y);
        if (rx == ry) {
            continue;
        }
        if (dsuSize[rx] < dsuSize[ry]) {
            swap(rx, ry);
        }
        dsu[ry] = rx;
        dsuSize[rx] += dsuSize[ry];
        int left = compNode[rx];
        int right = compNode[ry];
        int id = nodeCnt++;
        nodeWeight[id] = u;
        children[id].push_back(left);
        children[id].push_back(right);
        up[0][left] = id;
        up[0][right] = id;
        unordered_set<int> *big = typeSets[left];
        unordered_set<int> *small = typeSets[right];
        if (big->size() < small->size()) {
            swap(big, small);
        }
        for (int v : *small) {
            big->insert(v);
        }
        delete small;
        typeSets[id] = big;
        distinctCnt[id] = (int)big->size();
        compNode[rx] = id;
    }
    vector<int> depth(maxNodes, 0);
    vector<int> rootOf(maxNodes, -1);
    vector<int> stack;
    for (int i = 0; i < nodeCnt; i++) {
        if (up[0][i] == -1) {
            rootOf[i] = i;
            depth[i] = 0;
            stack.push_back(i);
        }
    }
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        for (int c : children[v]) {
            depth[c] = depth[v] + 1;
            rootOf[c] = rootOf[v];
            stack.push_back(c);
        }
    }
    for (int j = 1; j < LOG; j++) {
        for (int i = 0; i < nodeCnt; i++) {
            int mid = up[j - 1][i];
            up[j][i] = (mid == -1 ? -1 : up[j - 1][mid]);
        }
    }
    function<int(int, int)> lca = [&](int a, int b) {
        if (depth[a] < depth[b]) {
            swap(a, b);
        }
        int diff = depth[a] - depth[b];
        for (int j = 0; j < LOG; j++) {
            if (diff & (1 << j)) {
                a = up[j][a];
            }
        }
        if (a == b) {
            return a;
        }
        for (int j = LOG - 1; j >= 0; j--) {
            if (up[j][a] != up[j][b]) {
                a = up[j][a];
                b = up[j][b];
            }
        }
        return up[0][a];
    };
    for (int i = 0; i < q; i++) {
        int x = queries[i][0] - 1;
        int y = queries[i][1] - 1;
        int k = queries[i][2];
        if (rootOf[x] != rootOf[y]) {
            ans[i] = -1;
            continue;
        }
        int root = rootOf[x];
        if (distinctCnt[root] < k) {
            ans[i] = -1;
            continue;
        }
        int node = lca(x, y);
        if (distinctCnt[node] < k) {
            for (int j = LOG - 1; j >= 0; j--) {
                int anc = up[j][node];
                if (anc != -1 && distinctCnt[anc] < k) {
                    node = anc;
                }
            }
            node = up[0][node];
        }
        ans[i] = nodeWeight[node];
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

    int m = stoi(first_multiple_input[1]);

    int q = stoi(first_multiple_input[2]);

    string t_temp_temp;
    getline(cin, t_temp_temp);

    vector<string> t_temp = split(rtrim(t_temp_temp));

    vector<int> t(n);

    for (int i = 0; i < n; i++) {
        int t_item = stoi(t_temp[i]);

        t[i] = t_item;
    }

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

    vector<int> result = travel(t, roads, queries);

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
