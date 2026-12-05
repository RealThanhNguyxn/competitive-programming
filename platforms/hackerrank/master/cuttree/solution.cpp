#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

// Complete the cutTree function below.
long long cutTree(int n, int k, vector<vector<int>> edges) {
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < (int)edges.size(); i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> parent(n + 1, 0);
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
            if (v != parent[u]) {
                parent[v] = u;
                stack.push_back(v);
            }
        }
    }
    vector<vector<long long>> dp(n + 1);
    long long answer = 1;
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int u = order[idx];
        vector<long long> cur(k + 1, 0);
        cur[0] = 1;
        int curMax = 0;
        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            if (v == parent[u]) {
                continue;
            }
            vector<long long> nxt(k + 1, 0);
            for (int t1 = 0; t1 <= curMax; t1++) {
                if (cur[t1] == 0) {
                    continue;
                }
                if (t1 + 1 <= k) {
                    nxt[t1 + 1] += cur[t1];
                }
                for (int t2 = 0; t2 + t1 <= k; t2++) {
                    nxt[t1 + t2] += cur[t1] * dp[v][t2];
                }
            }
            cur = nxt;
            curMax = k;
        }
        dp[u] = cur;
        int limit = (u == 1) ? k : k - 1;
        for (int t = 0; t <= limit; t++) {
            answer += cur[t];
        }
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string nk_temp;
    getline(cin, nk_temp);

    vector<string> nk = split_string(nk_temp);

    int n = stoi(nk[0]);

    int k = stoi(nk[1]);

    vector<vector<int>> edges(n - 1);
    for (int i = 0; i < n - 1; i++) {
        edges[i].resize(2);

        for (int j = 0; j < 2; j++) {
            cin >> edges[i][j];
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    long long result = cutTree(n, k, edges);

    fout << result << "\n";

    fout.close();

    return 0;
}

vector<string> split_string(string input_string) {
    string::iterator new_end = unique(input_string.begin(), input_string.end(), [] (const char &x, const char &y) {
        return x == y and x == ' ';
    });

    input_string.erase(new_end, input_string.end());

    while (input_string[input_string.length() - 1] == ' ') {
        input_string.pop_back();
    }

    vector<string> splits;
    char delimiter = ' ';

    size_t i = 0;
    size_t pos = input_string.find(delimiter);

    while (pos != string::npos) {
        splits.push_back(input_string.substr(i, pos - i));

        i = pos + 1;
        pos = input_string.find(delimiter, i);
    }

    splits.push_back(input_string.substr(i, min(pos, input_string.length()) - i + 1));

    return splits;
}
