#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

/*
 * Complete the realEstateBroker function below.
 */
int realEstateBroker(vector<vector<int>> clients, vector<vector<int>> houses) {
    int n = (int)clients.size();
    int m = (int)houses.size();
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (houses[j][0] > clients[i][0] && houses[j][1] <= clients[i][1]) {
                adj[i].push_back(j);
            }
        }
    }
    struct Matcher {
        vector<vector<int>> *adj;
        int n;
        int m;
        vector<int> pairU;
        vector<int> pairV;
        vector<int> dist;
        int distNil;
        bool bfs() {
            queue<int> q;
            for (int u = 0; u < n; u++) {
                if (pairU[u] == -1) {
                    dist[u] = 0;
                    q.push(u);
                } else {
                    dist[u] = -1;
                }
            }
            distNil = -1;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                if (distNil != -1 && dist[u] >= distNil) {
                    continue;
                }
                for (size_t i = 0; i < (*adj)[u].size(); i++) {
                    int v = (*adj)[u][i];
                    int pu = pairV[v];
                    if (pu == -1) {
                        if (distNil == -1) {
                            distNil = dist[u] + 1;
                        }
                    } else if (dist[pu] == -1) {
                        dist[pu] = dist[u] + 1;
                        q.push(pu);
                    }
                }
            }
            return distNil != -1;
        }
        bool dfs(int u) {
            for (size_t i = 0; i < (*adj)[u].size(); i++) {
                int v = (*adj)[u][i];
                int pu = pairV[v];
                if (pu == -1) {
                    if (dist[u] + 1 == distNil) {
                        pairU[u] = v;
                        pairV[v] = u;
                        return true;
                    }
                } else if (dist[pu] == dist[u] + 1 && dfs(pu)) {
                    pairU[u] = v;
                    pairV[v] = u;
                    return true;
                }
            }
            dist[u] = -1;
            return false;
        }
        int maxMatching() {
            pairU.assign(n, -1);
            pairV.assign(m, -1);
            dist.assign(n, -1);
            int matching = 0;
            while (bfs()) {
                for (int u = 0; u < n; u++) {
                    if (pairU[u] == -1 && dfs(u)) {
                        matching++;
                    }
                }
            }
            return matching;
        }
    };
    Matcher matcher;
    matcher.adj = &adj;
    matcher.n = n;
    matcher.m = m;
    return matcher.maxMatching();

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string nm_temp;
    getline(cin, nm_temp);

    vector<string> nm = split_string(nm_temp);

    int n = stoi(nm[0]);

    int m = stoi(nm[1]);

    vector<vector<int>> clients(n);
    for (int clients_row_itr = 0; clients_row_itr < n; clients_row_itr++) {
        clients[clients_row_itr].resize(2);

        for (int clients_column_itr = 0; clients_column_itr < 2; clients_column_itr++) {
            cin >> clients[clients_row_itr][clients_column_itr];
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    vector<vector<int>> houses(m);
    for (int houses_row_itr = 0; houses_row_itr < m; houses_row_itr++) {
        houses[houses_row_itr].resize(2);

        for (int houses_column_itr = 0; houses_column_itr < 2; houses_column_itr++) {
            cin >> houses[houses_row_itr][houses_column_itr];
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int result = realEstateBroker(clients, houses);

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
