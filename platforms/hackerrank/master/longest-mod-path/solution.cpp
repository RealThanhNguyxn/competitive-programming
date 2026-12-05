#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'longestModPath' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY corridor
 *  2. 2D_INTEGER_ARRAY queries
 */

vector<int> longestModPath(vector<vector<int>> corridor, vector<vector<int>> queries) {
    int n = (int)corridor.size();
    struct Edge {
        int to;
        long long w;
        int id;
    };
    vector<vector<Edge>> adj(n + 1);
    for (int i = 0; i < n; i++) {
        int a = corridor[i][0];
        int b = corridor[i][1];
        long long x = corridor[i][2];
        Edge e1;
        e1.to = b;
        e1.w = x;
        e1.id = i;
        adj[a].push_back(e1);
        Edge e2;
        e2.to = a;
        e2.w = -x;
        e2.id = i;
        adj[b].push_back(e2);
    }
    vector<long long> dist(n + 1, 0);
    vector<char> visited(n + 1, 0);
    vector<char> isTreeEdge(n, 0);
    vector<int> stack;
    stack.push_back(1);
    visited[1] = 1;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        for (int i = 0; i < (int)adj[v].size(); i++) {
            Edge e = adj[v][i];
            if (!visited[e.to]) {
                visited[e.to] = 1;
                dist[e.to] = dist[v] + e.w;
                isTreeEdge[e.id] = 1;
                stack.push_back(e.to);
            }
        }
    }
    long long cycleSum = 0;
    for (int i = 0; i < n; i++) {
        if (!isTreeEdge[i]) {
            int a = corridor[i][0];
            int b = corridor[i][1];
            long long x = corridor[i][2];
            cycleSum = dist[a] + x - dist[b];
        }
    }
    auto llgcd = [&](long long a, long long b) -> long long {
        if (a < 0) {
            a = -a;
        }
        if (b < 0) {
            b = -b;
        }
        while (b != 0) {
            long long t = a % b;
            a = b;
            b = t;
        }
        return a;
    };
    vector<int> result;
    for (int i = 0; i < (int)queries.size(); i++) {
        int S = queries[i][0];
        int E = queries[i][1];
        long long M = queries[i][2];
        long long P = dist[E] - dist[S];
        long long g = llgcd(cycleSum, M);
        long long r0 = ((P % g) + g) % g;
        long long ans = r0 + g * ((M - 1 - r0) / g);
        result.push_back((int)ans);
    }
    return result;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> corridor(n);

    for (int i = 0; i < n; i++) {
        corridor[i].resize(3);

        string corridor_row_temp_temp;
        getline(cin, corridor_row_temp_temp);

        vector<string> corridor_row_temp = split(rtrim(corridor_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int corridor_row_item = stoi(corridor_row_temp[j]);

            corridor[i][j] = corridor_row_item;
        }
    }

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(3);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<int> result = longestModPath(corridor, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }

    fout << "\n";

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
