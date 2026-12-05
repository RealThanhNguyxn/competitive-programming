#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'numberGameOnATree' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY edges
 */

long long numberGameOnATree(int n, vector<vector<int>> edges) {
    if (n <= 1) {
        return 0;
    }
    struct Adj {
        int to;
        unsigned long long h1;
        unsigned long long h2;
    };
    int maxNode = n + 5;
    vector<vector<Adj>> tree(maxNode);
    unordered_map<int, pair<unsigned long long, unsigned long long>> hashMap;
    hashMap.reserve(edges.size() * 2 + 10);
    mt19937_64 rng(88172645463325252ULL);
    for (int i = 0; i < (int)edges.size(); i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        int w = edges[i][2];
        unsigned long long h1;
        unsigned long long h2;
        auto it = hashMap.find(w);
        if (it == hashMap.end()) {
            h1 = rng();
            if (h1 == 0) {
                h1 = 1;
            }
            h2 = rng();
            if (h2 == 0) {
                h2 = 1;
            }
            hashMap[w] = make_pair(h1, h2);
        } else {
            h1 = it->second.first;
            h2 = it->second.second;
        }
        tree[u].push_back({v, h1, h2});
        tree[v].push_back({u, h1, h2});
    }
    int root = edges.empty() ? 1 : edges[0][0];
    vector<unsigned long long> pref1(maxNode, 0);
    vector<unsigned long long> pref2(maxNode, 0);
    vector<int> parent(maxNode, -2);
    vector<int> stack;
    stack.reserve(n);
    vector<pair<unsigned long long, unsigned long long>> prefs;
    prefs.reserve(n);
    stack.push_back(root);
    parent[root] = -1;
    pref1[root] = 0;
    pref2[root] = 0;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        prefs.push_back(make_pair(pref1[u], pref2[u]));
        for (int i = 0; i < (int)tree[u].size(); i++) {
            int v = tree[u][i].to;
            if (parent[v] != -2) {
                continue;
            }
            parent[v] = u;
            pref1[v] = pref1[u] ^ tree[u][i].h1;
            pref2[v] = pref2[u] ^ tree[u][i].h2;
            stack.push_back(v);
        }
    }
    sort(prefs.begin(), prefs.end());
    long long losing = 0;
    long long run = 1;
    for (int i = 1; i < (int)prefs.size(); i++) {
        if (prefs[i] == prefs[i - 1]) {
            run++;
        } else {
            losing += run * (run - 1) / 2;
            run = 1;
        }
    }
    losing += run * (run - 1) / 2;
    long long total = (long long)n * (n - 1) / 2;
    return total - losing;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string g_temp;
    getline(cin, g_temp);

    int g = stoi(ltrim(rtrim(g_temp)));

    for (int g_itr = 0; g_itr < g; g_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        vector<vector<int>> edges(n - 1);

        for (int i = 0; i < n - 1; i++) {
            edges[i].resize(3);

            string edges_row_temp_temp;
            getline(cin, edges_row_temp_temp);

            vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

            for (int j = 0; j < 3; j++) {
                int edges_row_item = stoi(edges_row_temp[j]);

                edges[i][j] = edges_row_item;
            }
        }

        long long result = numberGameOnATree(n, edges);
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
