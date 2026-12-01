#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



int main()
{
    string road_nodes_edges_temp;
    getline(cin, road_nodes_edges_temp);

    vector<string> road_nodes_edges = split(rtrim(road_nodes_edges_temp));

    int road_nodes = stoi(road_nodes_edges[0]);
    int road_edges = stoi(road_nodes_edges[1]);

    vector<int> road_from(road_edges);
    vector<int> road_to(road_edges);
    vector<int> road_weight(road_edges);

    for (int i = 0; i < road_edges; i++) {
        string road_from_to_weight_temp;
        getline(cin, road_from_to_weight_temp);

        vector<string> road_from_to_weight = split(rtrim(road_from_to_weight_temp));

        int road_from_temp = stoi(road_from_to_weight[0]);
        int road_to_temp = stoi(road_from_to_weight[1]);
        int road_weight_temp = stoi(road_from_to_weight[2]);

        road_from[i] = road_from_temp;
        road_to[i] = road_to_temp;
        road_weight[i] = road_weight_temp;
    }

    int n = road_nodes;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < road_edges; i++) {
        int x = road_from[i];
        int y = road_to[i];
        int r = road_weight[i] % 10;
        adj[x].push_back({y, r});
        adj[y].push_back({x, (10 - r) % 10});
    }
    vector<int> pot(n + 1, -1);
    vector<long long> ans(10, 0);
    vector<int> st;
    for (int start = 1; start <= n; start++) {
        if (pot[start] != -1) {
            continue;
        }
        vector<int> compNodes;
        int g = 10;
        pot[start] = 0;
        st.clear();
        st.push_back(start);
        compNodes.push_back(start);
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                int c = adj[u][i].second;
                int nv = (pot[u] + c) % 10;
                if (pot[v] == -1) {
                    pot[v] = nv;
                    st.push_back(v);
                    compNodes.push_back(v);
                } else {
                    int cyc = (pot[u] + c - pot[v]) % 10;
                    if (cyc < 0) {
                        cyc += 10;
                    }
                    int gg = g;
                    int hh = cyc;
                    while (hh != 0) {
                        int t = gg % hh;
                        gg = hh;
                        hh = t;
                    }
                    g = gg;
                }
            }
        }
        long long cnt[10] = {0};
        for (size_t i = 0; i < compNodes.size(); i++) {
            cnt[pot[compNodes[i]]]++;
        }
        long long pairsDiff[10] = {0};
        for (int a = 0; a < 10; a++) {
            for (int b = 0; b < 10; b++) {
                int diff = (b - a + 10) % 10;
                pairsDiff[diff] += cnt[a] * cnt[b];
            }
        }
        pairsDiff[0] -= (long long)compNodes.size();
        for (int diff = 0; diff < 10; diff++) {
            if (pairsDiff[diff] == 0) {
                continue;
            }
            for (int d = 0; d < 10; d++) {
                if ((d - diff + 10) % g == 0) {
                    ans[d] += pairsDiff[diff];
                }
            }
        }
    }
    for (int d = 0; d < 10; d++) {
        cout << ans[d] << "\n";
    }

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
