#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'bytelandianTours' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY roads
 */

int bytelandianTours(int n, vector<vector<int>> roads) {
    const int MOD = 1000000007;
    if (n == 1) {
        return 1;
    }
    vector<vector<int>> adj(n);
    for (size_t i = 0; i < roads.size(); i++) {
        int u = roads[i][0];
        int v = roads[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(n, -1);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    stack.push_back(0);
    parent[0] = -2;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (size_t i = 0; i < adj[v].size(); i++) {
            int to = adj[v][i];
            if (parent[to] == -1) {
                parent[to] = v;
                stack.push_back(to);
            }
        }
    }
    vector<long long> fact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    vector<long long> P(n, 0);
    vector<long long> Q(n, 0);
    vector<int> subSize(n, 1);
    for (int oi = (int)order.size() - 1; oi >= 0; oi--) {
        int v = order[oi];
        vector<int> children;
        for (size_t i = 0; i < adj[v].size(); i++) {
            int to = adj[v][i];
            if (parent[to] == v) {
                children.push_back(to);
                subSize[v] += subSize[to];
            }
        }
        int k = (int)children.size();
        vector<int> nonLeaf;
        for (int i = 0; i < k; i++) {
            if (subSize[children[i]] > 1) {
                nonLeaf.push_back(children[i]);
            }
        }
        int m = (int)nonLeaf.size();
        if (k == 0) {
            P[v] = 0;
            Q[v] = 0;
        } else {
            if (m == 0) {
                P[v] = fact[k];
            } else if (m == 1) {
                P[v] = P[nonLeaf[0]] * fact[k - 1] % MOD;
            } else {
                P[v] = 0;
            }
            if (k < 2) {
                Q[v] = 0;
            } else if (m == 0) {
                Q[v] = fact[k] * (k - 1) % MOD * 500000004 % MOD;
            } else if (m == 1) {
                Q[v] = (k - 1) * fact[k - 1] % MOD * P[nonLeaf[0]] % MOD;
            } else if (m == 2) {
                Q[v] = (k - 1) * fact[k - 2] % MOD * P[nonLeaf[0]] % MOD * P[nonLeaf[1]] % MOD;
            } else {
                Q[v] = 0;
            }
        }
    }
    vector<int> rootChildren;
    for (size_t i = 0; i < adj[0].size(); i++) {
        int to = adj[0][i];
        if (parent[to] == 0) {
            rootChildren.push_back(to);
        }
    }
    int k = (int)rootChildren.size();
    vector<int> nonLeaf;
    for (int i = 0; i < k; i++) {
        if (subSize[rootChildren[i]] > 1) {
            nonLeaf.push_back(rootChildren[i]);
        }
    }
    int m = (int)nonLeaf.size();
    long long ans;
    if (k == 1) {
        int w = rootChildren[0];
        if (subSize[w] == 1) {
            ans = 1;
        } else {
            ans = (2 * P[w] + 2 * Q[w]) % MOD;
        }
    } else if (m == 0) {
        ans = fact[k];
    } else if (m == 1) {
        ans = 2 * fact[k - 1] % MOD * P[nonLeaf[0]] % MOD;
    } else if (m == 2) {
        ans = 2 * fact[k - 2] % MOD * P[nonLeaf[0]] % MOD * P[nonLeaf[1]] % MOD;
    } else {
        ans = 0;
    }
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        vector<vector<int>> roads(n - 1);

        for (int i = 0; i < n - 1; i++) {
            roads[i].resize(2);

            string roads_row_temp_temp;
            getline(cin, roads_row_temp_temp);

            vector<string> roads_row_temp = split(rtrim(roads_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int roads_row_item = stoi(roads_row_temp[j]);

                roads[i][j] = roads_row_item;
            }
        }

        int result = bytelandianTours(n, roads);

        fout << result << "\n";
    }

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
