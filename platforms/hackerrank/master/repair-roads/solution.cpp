#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'repairRoads' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY roads
 */

int repairRoads(int n, vector<vector<int>> roads) {
    if (n <= 1) {
        return 0;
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
    const int NEG = -1000000000;
    vector<array<int, 3>> dp(n);
    for (int oi = (int)order.size() - 1; oi >= 0; oi--) {
        int v = order[oi];
        vector<int> children;
        for (size_t i = 0; i < adj[v].size(); i++) {
            int to = adj[v][i];
            if (parent[to] == v) {
                children.push_back(to);
            }
        }
        int k = (int)children.size();
        vector<array<int, 3>> best(k);
        for (int i = 0; i < k; i++) {
            for (int d = 0; d <= 2; d++) {
                int mx = NEG;
                for (int s = 0; s + d <= 2; s++) {
                    mx = max(mx, dp[children[i]][s]);
                }
                best[i][d] = mx;
            }
        }
        bool isRoot = (v == 0);
        for (int t = 0; t <= 2; t++) {
            if (isRoot && t > 0) {
                dp[v][t] = NEG;
                continue;
            }
            int cur[3][2][2];
            int nxt[3][2][2];
            for (int a = 0; a < 3; a++) {
                for (int b = 0; b < 2; b++) {
                    for (int c = 0; c < 2; c++) {
                        cur[a][b][c] = NEG;
                    }
                }
            }
            cur[0][0][0] = 0;
            for (int i = 0; i < k; i++) {
                for (int a = 0; a < 3; a++) {
                    for (int b = 0; b < 2; b++) {
                        for (int c = 0; c < 2; c++) {
                            nxt[a][b][c] = NEG;
                        }
                    }
                }
                for (int a = 0; a < 3; a++) {
                    for (int b = 0; b < 2; b++) {
                        for (int c = 0; c < 2; c++) {
                            if (cur[a][b][c] == NEG) {
                                continue;
                            }
                            for (int d = 0; d <= 2; d++) {
                                if (best[i][d] == NEG) {
                                    continue;
                                }
                                int na = a + (d == 1 ? 1 : 0);
                                if (na > 2) {
                                    na = 2;
                                }
                                int nb = b ^ (d == 1 ? 1 : 0);
                                int nc = (c || d == 2) ? 1 : 0;
                                int val = cur[a][b][c] + 2 * best[i][d] + d;
                                nxt[na][nb][nc] = max(nxt[na][nb][nc], val);
                            }
                        }
                    }
                }
                for (int a = 0; a < 3; a++) {
                    for (int b = 0; b < 2; b++) {
                        for (int c = 0; c < 2; c++) {
                            cur[a][b][c] = nxt[a][b][c];
                        }
                    }
                }
            }
            int ans = NEG;
            for (int a = 0; a < 3; a++) {
                for (int b = 0; b < 2; b++) {
                    for (int c = 0; c < 2; c++) {
                        if (cur[a][b][c] == NEG) {
                            continue;
                        }
                        int parity = b ^ (t == 1 ? 1 : 0);
                        int has2 = (c || t == 2) ? 1 : 0;
                        int n1total = a + (t == 1 ? 1 : 0);
                        if (parity != 0) {
                            continue;
                        }
                        if (has2 && n1total < 2) {
                            continue;
                        }
                        int total2 = cur[a][b][c] + t;
                        ans = max(ans, total2 / 2);
                    }
                }
            }
            dp[v][t] = ans;
        }
    }
    return (n - 1) - dp[0][0];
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

        int result = repairRoads(n, roads);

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
