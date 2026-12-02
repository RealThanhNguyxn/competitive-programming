#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'jennysSubtrees' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER r
 *  3. 2D_INTEGER_ARRAY edges
 */

int jennysSubtrees(int n, int r, vector<vector<int>> edges) {
    if (n <= 0) {
        return 0;
    }
    vector<vector<int>> adj(n);
    bool hasZero = false;
    bool hasN = false;
    for (int i = 0; i < (int)edges.size(); i++) {
        for (int j = 0; j < (int)edges[i].size(); j++) {
            if (edges[i][j] == 0) {
                hasZero = true;
            }
            if (edges[i][j] == n) {
                hasN = true;
            }
        }
    }
    int base = 1;
    if (hasZero && !hasN) {
        base = 0;
    }
    for (int i = 0; i < (int)edges.size(); i++) {
        if ((int)edges[i].size() < 2) {
            continue;
        }
        int u = edges[i][0] - base;
        int v = edges[i][1] - base;
        if (u < 0 || u >= n || v < 0 || v >= n) {
            continue;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    auto splitmix = [](unsigned long long x) -> unsigned long long {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    };
    set<pair<unsigned long long, unsigned long long>> uniSet;
    set<pair<unsigned long long, unsigned long long>> biSet;
    vector<int> dist(n, -1);
    vector<int> nodes;
    nodes.reserve(n);
    vector<int> q;
    q.reserve(n);
    for (int center = 0; center < n; center++) {
        for (int i = 0; i < n; i++) {
            dist[i] = -1;
        }
        nodes.clear();
        q.clear();
        q.push_back(center);
        dist[center] = 0;
        size_t qhead = 0;
        while (qhead < q.size()) {
            int u = q[qhead];
            qhead++;
            nodes.push_back(u);
            if (dist[u] == r) {
                continue;
            }
            for (int i = 0; i < (int)adj[u].size(); i++) {
                int v = adj[u][i];
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push_back(v);
                }
            }
        }
        vector<int> centers;
        if ((int)nodes.size() == 1) {
            centers.push_back(nodes[0]);
        } else {
            vector<int> deg(n, 0);
            vector<int> leaves;
            leaves.reserve(nodes.size());
            for (int i = 0; i < (int)nodes.size(); i++) {
                int u = nodes[i];
                int cnt = 0;
                for (int j = 0; j < (int)adj[u].size(); j++) {
                    int v = adj[u][j];
                    if (dist[v] != -1) {
                        cnt++;
                    }
                }
                deg[u] = cnt;
                if (cnt <= 1) {
                    leaves.push_back(u);
                }
            }
            int remaining = (int)nodes.size();
            size_t leafHead = 0;
            while (remaining > 2) {
                int sz = (int)leaves.size() - (int)leafHead;
                remaining -= sz;
                for (int i = 0; i < sz; i++) {
                    int u = leaves[leafHead];
                    leafHead++;
                    for (int j = 0; j < (int)adj[u].size(); j++) {
                        int v = adj[u][j];
                        if (dist[v] != -1) {
                            deg[v]--;
                            if (deg[v] == 1) {
                                leaves.push_back(v);
                            }
                        }
                    }
                }
            }
            for (size_t i = leafHead; i < leaves.size(); i++) {
                centers.push_back(leaves[i]);
            }
        }
        auto rootedHash = [&](int root, int excludedParent) -> pair<unsigned long long, unsigned long long> {
            vector<int> parent(n, -1);
            vector<int> order;
            order.reserve(nodes.size());
            vector<int> stack;
            stack.push_back(root);
            parent[root] = excludedParent;
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                order.push_back(u);
                for (int i = 0; i < (int)adj[u].size(); i++) {
                    int v = adj[u][i];
                    if (dist[v] == -1) {
                        continue;
                    }
                    if (v == parent[u]) {
                        continue;
                    }
                    parent[v] = u;
                    stack.push_back(v);
                }
            }
            vector<unsigned long long> hash1(n, 0);
            vector<unsigned long long> hash2(n, 0);
            vector<int> subSize(n, 0);
            for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
                int u = order[idx];
                vector<pair<unsigned long long, unsigned long long>> childHashes;
                int sz = 1;
                for (int i = 0; i < (int)adj[u].size(); i++) {
                    int v = adj[u][i];
                    if (dist[v] != -1 && parent[v] == u) {
                        childHashes.push_back(make_pair(hash1[v], hash2[v]));
                        sz += subSize[v];
                    }
                }
                sort(childHashes.begin(), childHashes.end());
                unsigned long long h1 = 1469598103934665603ULL;
                h1 ^= (unsigned long long)(childHashes.size() + 1) * 1099511628211ULL;
                h1 ^= (unsigned long long)sz * 14029467366897019727ULL;
                for (int i = 0; i < (int)childHashes.size(); i++) {
                    h1 ^= splitmix(childHashes[i].first + 0x9e3779b97f4a7c15ULL);
                    h1 = splitmix(h1);
                }
                unsigned long long h2 = 1099511628211ULL ^ 0x123456789abcdefULL;
                h2 ^= (unsigned long long)(childHashes.size() + 7) * 1469598103934665603ULL;
                h2 ^= (unsigned long long)sz * 1099511628211ULL;
                for (int i = (int)childHashes.size() - 1; i >= 0; i--) {
                    h2 ^= splitmix(childHashes[i].second + 0xbf58476d1ce4e5b9ULL);
                    h2 = splitmix(h2);
                }
                hash1[u] = h1;
                hash2[u] = h2;
                subSize[u] = sz;
            }
            return make_pair(hash1[root], hash2[root]);
        };
        if ((int)centers.size() == 1) {
            pair<unsigned long long, unsigned long long> h = rootedHash(centers[0], -1);
            uniSet.insert(h);
        } else if ((int)centers.size() >= 2) {
            pair<unsigned long long, unsigned long long> ha = rootedHash(centers[0], centers[1]);
            pair<unsigned long long, unsigned long long> hb = rootedHash(centers[1], centers[0]);
            if (hb < ha) {
                pair<unsigned long long, unsigned long long> tmp = ha;
                ha = hb;
                hb = tmp;
            }
            unsigned long long ch1 = splitmix(ha.first ^ (hb.first + 0x9e3779b97f4a7c15ULL) ^ 0xB1CE123456789ULL);
            unsigned long long ch2 = splitmix(ha.second ^ (hb.second + 0x9e3779b97f4a7c15ULL) ^ 0xB1CE987654321ULL);
            biSet.insert(make_pair(ch1, ch2));
        }
    }
    return (int)(uniSet.size() + biSet.size());


}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int r = stoi(first_multiple_input[1]);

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

    int result = jennysSubtrees(n, r, edges);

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
