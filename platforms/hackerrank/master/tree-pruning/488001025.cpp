#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'treePrunning' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY weights
 *  3. 2D_INTEGER_ARRAY tree
 */

long treePrunning(int k, vector<int> weights, vector<vector<int>> tree) {
    int n = (int)weights.size();
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < (int)tree.size(); i++) {
        int u = tree[i][0];
        int v = tree[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(n + 1, 0);
    vector<vector<int>> children(n + 1);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    stack.push_back(1);
    parent[1] = -1;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            if (v == parent[u]) {
                continue;
            }
            parent[v] = u;
            children[u].push_back(v);
            stack.push_back(v);
        }
    }
    const long long NEG = (long long)-4e18;
    vector<vector<long long>> dp(n + 1);
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        vector<long long> cur(1, weights[u - 1]);
        int curMax = 0;
        for (int i = 0; i < (int)children[u].size(); i++) {
            int v = children[u][i];
            int childMax = (int)dp[v].size() - 1;
            int newMax = min(k, curMax + childMax);
            vector<long long> nxt(newMax + 1, NEG);
            for (int t = 0; t <= curMax; t++) {
                if (cur[t] == NEG) {
                    continue;
                }
                for (int s = 0; s <= childMax && t + s <= newMax; s++) {
                    if (dp[v][s] == NEG) {
                        continue;
                    }
                    long long cand = cur[t] + dp[v][s];
                    if (cand > nxt[t + s]) {
                        nxt[t + s] = cand;
                    }
                }
            }
            cur.swap(nxt);
            curMax = newMax;
            dp[v].clear();
            dp[v].shrink_to_fit();
        }
        if (u != 1) {
            if ((int)cur.size() >= 2) {
                if (cur[1] < 0) {
                    cur[1] = 0;
                }
            } else {
                cur.push_back(0);
            }
        }
        dp[u].swap(cur);
    }
    long long ans = 0;
    for (int t = 0; t < (int)dp[1].size(); t++) {
        if (dp[1][t] > ans) {
            ans = dp[1][t];
        }
    }
    return (long)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    string weights_temp_temp;
    getline(cin, weights_temp_temp);

    vector<string> weights_temp = split(rtrim(weights_temp_temp));

    vector<int> weights(n);

    for (int i = 0; i < n; i++) {
        int weights_item = stoi(weights_temp[i]);

        weights[i] = weights_item;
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

    long result = treePrunning(k, weights, tree);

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
