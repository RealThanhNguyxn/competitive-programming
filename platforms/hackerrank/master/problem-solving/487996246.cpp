#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'problemSolving' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY v
 */

int problemSolving(int k, vector<int> v) {
    int n = (int)v.size();
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (abs(v[i] - v[j]) >= k) {
                adj[i].push_back(j);
            }
        }
    }
    vector<int> pairU(n, -1);
    vector<int> pairV(n, -1);
    vector<int> dist(n, 0);
    auto bfs = [&]() {
        queue<int> q;
        for (int u = 0; u < n; u++) {
            if (pairU[u] == -1) {
                dist[u] = 0;
                q.push(u);
            } else {
                dist[u] = -1;
            }
        }
        bool found = false;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (size_t i = 0; i < adj[u].size(); i++) {
                int w = adj[u][i];
                int pu = pairV[w];
                if (pu != -1 && dist[pu] == -1) {
                    dist[pu] = dist[u] + 1;
                    q.push(pu);
                }
                if (pu == -1) {
                    found = true;
                }
            }
        }
        return found;
    };
    function<bool(int)> dfs = [&](int u) {
        for (size_t i = 0; i < adj[u].size(); i++) {
            int w = adj[u][i];
            int pu = pairV[w];
            if (pu == -1 || (dist[pu] == dist[u] + 1 && dfs(pu))) {
                pairU[u] = w;
                pairV[w] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    };
    int matching = 0;
    while (bfs()) {
        for (int u = 0; u < n; u++) {
            if (pairU[u] == -1 && dfs(u)) {
                matching++;
            }
        }
    }
    return n - matching;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int k = stoi(first_multiple_input[1]);

        string v_temp_temp;
        getline(cin, v_temp_temp);

        vector<string> v_temp = split(rtrim(v_temp_temp));

        vector<int> v(n);

        for (int i = 0; i < n; i++) {
            int v_item = stoi(v_temp[i]);

            v[i] = v_item;
        }

        int result = problemSolving(k, v);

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
