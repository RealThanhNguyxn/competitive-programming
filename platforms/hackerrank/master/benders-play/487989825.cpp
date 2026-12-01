#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'bendersPlay' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY paths
 *  3. INTEGER_ARRAY query
 */

string bendersPlay(int n, const vector<vector<int>> &paths, vector<int> query) {
    static vector<int> grundy;
    static bool computed = false;
    if (!computed) {
        computed = true;
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < (int)paths.size(); i++) {
            adj[paths[i][0]].push_back(paths[i][1]);
        }
        grundy.assign(n + 1, -1);
        vector<int> seen(n + 2, 0);
        int stamp = 1;
        vector<int> stack;
        vector<int> itidx(n + 1, 0);
        for (int s = 1; s <= n; s++) {
            if (grundy[s] != -1) {
                continue;
            }
            stack.push_back(s);
            while (!stack.empty()) {
                int v = stack.back();
                if (itidx[v] < (int)adj[v].size()) {
                    int u = adj[v][itidx[v]];
                    itidx[v]++;
                    if (grundy[u] == -1) {
                        stack.push_back(u);
                    }
                } else {
                    stamp++;
                    for (int i = 0; i < (int)adj[v].size(); i++) {
                        seen[grundy[adj[v][i]]] = stamp;
                    }
                    int g = 0;
                    while (seen[g] == stamp) {
                        g++;
                    }
                    grundy[v] = g;
                    stack.pop_back();
                }
            }
        }
    }
    int xorsum = 0;
    for (int i = 0; i < (int)query.size(); i++) {
        xorsum ^= grundy[query[i]];
    }
    if (xorsum != 0) {
        return "Bumi";
    }
    return "Iroh";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> paths(m);

    for (int i = 0; i < m; i++) {
        paths[i].resize(2);

        string paths_row_temp_temp;
        getline(cin, paths_row_temp_temp);

        vector<string> paths_row_temp = split(rtrim(paths_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int paths_row_item = stoi(paths_row_temp[j]);

            paths[i][j] = paths_row_item;
        }
    }

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string query_count_temp;
        getline(cin, query_count_temp);

        int query_count = stoi(ltrim(rtrim(query_count_temp)));

        string query_temp_temp;
        getline(cin, query_temp_temp);

        vector<string> query_temp = split(rtrim(query_temp_temp));

        vector<int> query(query_count);

        for (int i = 0; i < query_count; i++) {
            int query_item = stoi(query_temp[i]);

            query[i] = query_item;
        }

        string result = bendersPlay(n, paths, query);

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
