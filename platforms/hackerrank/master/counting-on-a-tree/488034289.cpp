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
 *  1. INTEGER_ARRAY c
 *  2. 2D_INTEGER_ARRAY tree
 *  3. 2D_INTEGER_ARRAY queries
 */

vector<int> solve(vector<int> c, vector<vector<int>> tree, vector<vector<int>> queries) {
    int n = (int)c.size();
    int q = (int)queries.size();
    vector<vector<int>> adj(n + 1);
    for (size_t i = 0; i < tree.size(); i++) {
        int u = tree[i][0];
        int v = tree[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> vals = c;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<int> col(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        col[i] = (int)(lower_bound(vals.begin(), vals.end(), c[i - 1]) - vals.begin());
    }
    vector<vector<int>> occ(m);
    for (int i = 1; i <= n; i++) {
        occ[col[i]].push_back(i);
    }
    const int LOG = 20;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<int> depthArr(n + 1, 0);
    vector<int> parentArr(n + 1, 0);
    vector<int> tin(n + 1, 0);
    vector<int> tout(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    int timer = 0;
    vector<tuple<int, int, int>> stack;
    stack.push_back(make_tuple(1, 0, 0));
    while (!stack.empty()) {
        tuple<int, int, int> cur = stack.back();
        stack.pop_back();
        int u = get<0>(cur);
        int p = get<1>(cur);
        int state = get<2>(cur);
        if (state == 0) {
            tin[u] = ++timer;
            order.push_back(u);
            parentArr[u] = p;
            up[0][u] = p;
            stack.push_back(make_tuple(u, p, 1));
            for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                int v = adj[u][i];
                if (v == p) {
                    continue;
                }
                depthArr[v] = depthArr[u] + 1;
                stack.push_back(make_tuple(v, u, 0));
            }
        } else {
            tout[u] = timer;
        }
    }
    for (int k = 1; k < LOG; k++) {
        for (int v = 1; v <= n; v++) {
            int mid = up[k - 1][v];
            up[k][v] = (mid == 0 ? 0 : up[k - 1][mid]);
        }
    }
    auto lca = [&](int a, int b) {
        if (tin[a] <= tin[b] && tin[b] <= tout[a]) {
            return a;
        }
        if (tin[b] <= tin[a] && tin[a] <= tout[b]) {
            return b;
        }
        for (int k = LOG - 1; k >= 0; k--) {
            int na = up[k][a];
            if (na != 0 && !(tin[na] <= tin[b] && tin[b] <= tout[na])) {
                a = na;
            }
        }
        return parentArr[a];
    };
    auto distNodes = [&](int a, int b) {
        int w = lca(a, b);
        return depthArr[a] + depthArr[b] - 2 * depthArr[w];
    };
    auto onPath = [&](int p, int a, int b) {
        return distNodes(a, b) == distNodes(a, p) + distNodes(p, b);
    };
    struct QInfo {
        int aNodes[4];
        int bNodes[4];
        int inter;
    };
    vector<QInfo> qinfo(q);
    vector<long long> ans(q, 0);
    for (int i = 0; i < q; i++) {
        int w = queries[i][0];
        int x = queries[i][1];
        int y = queries[i][2];
        int z = queries[i][3];
        int l1 = lca(w, x);
        int l2 = lca(y, z);
        qinfo[i].aNodes[0] = w;
        qinfo[i].aNodes[1] = x;
        qinfo[i].aNodes[2] = l1;
        qinfo[i].aNodes[3] = parentArr[l1];
        qinfo[i].bNodes[0] = y;
        qinfo[i].bNodes[1] = z;
        qinfo[i].bNodes[2] = l2;
        qinfo[i].bNodes[3] = parentArr[l2];
        int ends[4] = {w, x, y, z};
        vector<int> cand;
        for (int a = 0; a < 4; a++) {
            cand.push_back(ends[a]);
            for (int b = a + 1; b < 4; b++) {
                cand.push_back(lca(ends[a], ends[b]));
            }
        }
        vector<int> filt;
        for (size_t a = 0; a < cand.size(); a++) {
            int node = cand[a];
            if (onPath(node, w, x) && onPath(node, y, z)) {
                filt.push_back(node);
            }
        }
        int best = 0;
        for (size_t a = 0; a < filt.size(); a++) {
            for (size_t b = a + 1; b < filt.size(); b++) {
                int d = distNodes(filt[a], filt[b]);
                if (d > best) {
                    best = d;
                }
            }
        }
        qinfo[i].inter = filt.empty() ? 0 : best + 1;
    }
    const int TH = 80;
    vector<int> heavyColors;
    vector<char> isHeavy(m, 0);
    for (int i = 0; i < m; i++) {
        if ((int)occ[i].size() > TH) {
            isHeavy[i] = 1;
            heavyColors.push_back(i);
        }
    }
    vector<int> pref(n + 1, 0);
    for (size_t hi = 0; hi < heavyColors.size(); hi++) {
        int hc = heavyColors[hi];
        pref[0] = 0;
        for (size_t oi = 0; oi < order.size(); oi++) {
            int u = order[oi];
            pref[u] = pref[parentArr[u]] + (col[u] == hc ? 1 : 0);
        }
        for (int i = 0; i < q; i++) {
            int cntA = pref[qinfo[i].aNodes[0]] + pref[qinfo[i].aNodes[1]] - pref[qinfo[i].aNodes[2]] - pref[qinfo[i].aNodes[3]];
            int cntB = pref[qinfo[i].bNodes[0]] + pref[qinfo[i].bNodes[1]] - pref[qinfo[i].bNodes[2]] - pref[qinfo[i].bNodes[3]];
            ans[i] += (long long)cntA * cntB;
        }
    }
    struct SubQ {
        int b;
        int idx;
        int sign;
    };
    vector<vector<SubQ>> subsAt(n + 1);
    int signs[4] = {1, 1, -1, -1};
    for (int i = 0; i < q; i++) {
        for (int a = 0; a < 4; a++) {
            for (int b = 0; b < 4; b++) {
                int nodeA = qinfo[i].aNodes[a];
                int nodeB = qinfo[i].bNodes[b];
                if (nodeA == 0 || nodeB == 0) {
                    continue;
                }
                SubQ sq;
                sq.b = nodeB;
                sq.idx = i;
                sq.sign = signs[a] * signs[b];
                subsAt[nodeA].push_back(sq);
            }
        }
    }
    vector<vector<int>> pairsAt(n + 1);
    for (int i = 0; i < m; i++) {
        if (isHeavy[i]) {
            continue;
        }
        for (size_t a = 0; a < occ[i].size(); a++) {
            for (size_t b = 0; b < occ[i].size(); b++) {
                pairsAt[occ[i][a]].push_back(occ[i][b]);
            }
        }
    }
    int bitSize = n + 2;
    vector<int> bit(bitSize + 2, 0);
    auto bitAdd = [&](int idx, int val) {
        for (; idx <= bitSize; idx += idx & -idx) {
            bit[idx] += val;
        }
    };
    auto rangeAdd = [&](int l, int r, int val) {
        bitAdd(l, val);
        if (r + 1 <= bitSize) {
            bitAdd(r + 1, -val);
        }
    };
    auto pointQuery = [&](int idx) {
        int sum = 0;
        for (; idx > 0; idx -= idx & -idx) {
            sum += bit[idx];
        }
        return sum;
    };
    vector<tuple<int, int, int>> stack2;
    stack2.push_back(make_tuple(1, 0, 0));
    while (!stack2.empty()) {
        tuple<int, int, int> cur = stack2.back();
        stack2.pop_back();
        int u = get<0>(cur);
        int p = get<1>(cur);
        int state = get<2>(cur);
        if (state == 0) {
            for (size_t i = 0; i < pairsAt[u].size(); i++) {
                int node = pairsAt[u][i];
                rangeAdd(tin[node], tout[node], 1);
            }
            for (size_t i = 0; i < subsAt[u].size(); i++) {
                int g = pointQuery(tin[subsAt[u][i].b]);
                ans[subsAt[u][i].idx] += (long long)subsAt[u][i].sign * g;
            }
            stack2.push_back(make_tuple(u, p, 1));
            for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                int v = adj[u][i];
                if (v == p) {
                    continue;
                }
                stack2.push_back(make_tuple(v, u, 0));
            }
        } else {
            for (size_t i = 0; i < pairsAt[u].size(); i++) {
                int node = pairsAt[u][i];
                rangeAdd(tin[node], tout[node], -1);
            }
        }
    }
    vector<int> result(q);
    for (int i = 0; i < q; i++) {
        ans[i] -= qinfo[i].inter;
        result[i] = (int)ans[i];
    }
    return result;

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);

    string c_temp_temp;
    getline(cin, c_temp_temp);

    vector<string> c_temp = split(rtrim(c_temp_temp));

    vector<int> c(n);

    for (int i = 0; i < n; i++) {
        int c_item = stoi(c_temp[i]);

        c[i] = c_item;
    }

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
        queries[i].resize(4);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 4; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<int> result = solve(c, tree, queries);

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
