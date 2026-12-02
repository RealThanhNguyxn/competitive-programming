#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'balancedForest' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY c
 *  2. 2D_INTEGER_ARRAY edges
 */

long long balancedForest(vector<int> c, vector<vector<int>> edges) {
    int n = (int)c.size();
    if (n < 2) {
        return -1;
    }
    vector<vector<int>> adj(n);
    for (int i = 0; i < (int)edges.size(); i++) {
        int u = edges[i][0] - 1;
        int v = edges[i][1] - 1;
        if (u < 0 || u >= n || v < 0 || v >= n) {
            continue;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(n, -1);
    vector<int> order;
    order.reserve(n);
    vector<int> tin(n, 0);
    vector<int> tout(n, 0);
    int timer = 0;
    vector<pair<int, int>> stack;
    stack.push_back(make_pair(0, 0));
    parent[0] = -2;
    while (!stack.empty()) {
        pair<int, int> cur = stack.back();
        stack.pop_back();
        int u = cur.first;
        int idx = cur.second;
        if (idx == 0) {
            tin[u] = timer;
            timer++;
            order.push_back(u);
        }
        if (idx < (int)adj[u].size()) {
            stack.push_back(make_pair(u, idx + 1));
            int v = adj[u][idx];
            if (v == parent[u]) {
                continue;
            }
            if (parent[v] != -1) {
                continue;
            }
            parent[v] = u;
            stack.push_back(make_pair(v, 0));
        } else {
            tout[u] = timer;
        }
    }
    vector<long long> sub(n, 0);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        long long sum = c[u];
        for (int j = 0; j < (int)adj[u].size(); j++) {
            int v = adj[u][j];
            if (parent[v] == u) {
                sum += sub[v];
            }
        }
        sub[u] = sum;
    }
    long long total = sub[0];
    unordered_map<long long, vector<int>> bySum;
    bySum.reserve(n * 2);
    for (int i = 1; i < n; i++) {
        bySum[sub[i]].push_back(i);
    }
    long long best = -1;
    unordered_set<long long> feasible;
    vector<long long> candidates;
    for (int i = 1; i < n; i++) {
        long long t1 = sub[i];
        if (3 * t1 >= total && 2 * t1 < total) {
            candidates.push_back(t1);
        }
        long long t2 = total - sub[i];
        if (3 * t2 >= total && 2 * t2 < total) {
            candidates.push_back(t2);
        }
    }
    sort(candidates.begin(), candidates.end());
    candidates.erase(unique(candidates.begin(), candidates.end()), candidates.end());
    for (int i = 0; i < (int)candidates.size(); i++) {
        long long t = candidates[i];
        long long small = total - 2 * t;
        auto itT = bySum.find(t);
        if (itT == bySum.end()) {
            continue;
        }
        if ((int)itT->second.size() >= 2) {
            feasible.insert(t);
            continue;
        }
        auto itS = bySum.find(small);
        if (itS == bySum.end()) {
            continue;
        }
        int a = itT->second[0];
        for (int j = 0; j < (int)itS->second.size(); j++) {
            int b = itS->second[j];
            bool aAncestorOfB = tin[a] <= tin[b] && tin[b] < tout[a];
            if (!aAncestorOfB) {
                feasible.insert(t);
                break;
            }
        }
    }
    unordered_set<long long> ancestors;
    ancestors.reserve(n * 2);
    vector<pair<int, int>> stack2;
    stack2.push_back(make_pair(0, 0));
    while (!stack2.empty()) {
        pair<int, int> cur = stack2.back();
        stack2.pop_back();
        int u = cur.first;
        int state = cur.second;
        if (state == 1) {
            ancestors.erase(sub[u]);
            continue;
        }
        if (u != 0) {
            long long s = sub[u];
            if (3 * s >= total && 2 * s < total) {
                long long t = s;
                if (ancestors.find(2 * t) != ancestors.end()) {
                    feasible.insert(t);
                }
                if (ancestors.find(total - t) != ancestors.end()) {
                    feasible.insert(t);
                }
            }
            if ((total - s) % 2 == 0) {
                long long t = (total - s) / 2;
                if (3 * t >= total && 2 * t < total) {
                    if (ancestors.find(total - t) != ancestors.end()) {
                        feasible.insert(t);
                    }
                }
            }
        }
        ancestors.insert(sub[u]);
        stack2.push_back(make_pair(u, 1));
        for (int j = (int)adj[u].size() - 1; j >= 0; j--) {
            int v = adj[u][j];
            if (parent[v] == u) {
                stack2.push_back(make_pair(v, 0));
            }
        }
    }
    for (auto it = feasible.begin(); it != feasible.end(); ++it) {
        long long t = *it;
        if (best == -1 || t < best) {
            best = t;
        }
    }
    if (best != -1) {
        return 3 * best - total;
    }
    if (total % 2 == 0) {
        auto it = bySum.find(total / 2);
        if (it != bySum.end()) {
            return total / 2;
        }
    }
    return -1;


}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        string c_temp_temp;
        getline(cin, c_temp_temp);

        vector<string> c_temp = split(rtrim(c_temp_temp));

        vector<int> c(n);

        for (int i = 0; i < n; i++) {
            int c_item = stoi(c_temp[i]);

            c[i] = c_item;
        }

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

        long long result = balancedForest(c, edges);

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
