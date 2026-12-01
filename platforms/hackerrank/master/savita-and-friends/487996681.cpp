#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return a DOUBLE_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER k
 *  3. 2D_INTEGER_ARRAY roads
 */

vector<double> solve(int n, int k, vector<vector<int>> roads) {
    vector<vector<pair<int, long long>>> adj(n);
    for (size_t i = 0; i < roads.size(); i++) {
        int u = roads[i][0] - 1;
        int v = roads[i][1] - 1;
        long long w = roads[i][2];
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    int A = roads[k - 1][0] - 1;
    int B = roads[k - 1][1] - 1;
    long long C = roads[k - 1][2];
    const long long INF = (long long)4e18;
    auto dijkstra = [&](int src) {
        vector<long long> dist(n, INF);
        using pli = pair<long long, int>;
        priority_queue<pli, vector<pli>, greater<pli>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            pli top = pq.top();
            pq.pop();
            long long du = top.first;
            int u = top.second;
            if (du > dist[u]) {
                continue;
            }
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                long long nd = du + adj[u][i].second;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    pq.push({nd, v});
                }
            }
        }
        return dist;
    };
    vector<long long> p = dijkstra(A);
    vector<long long> qq = dijkstra(B);
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) {
        return p[x] > p[y];
    });
    auto sweep = [&](long long T2) {
        long long reach = 0;
        for (int i = 0; i < n; i++) {
            int id = ord[i];
            long long l2 = T2 - 2 * p[id];
            long long r2 = 2 * qq[id] + 2 * C - T2;
            if (l2 < reach) {
                if (r2 > reach) {
                    reach = r2;
                }
            } else {
                break;
            }
        }
        return reach;
    };
    long long hi = 0;
    for (int i = 0; i < n; i++) {
        long long cand = min(p[i], qq[i] + C);
        if (cand > hi) {
            hi = cand;
        }
    }
    long long lo = -1;
    long long hiT = 2 * hi;
    while (hiT - lo > 1) {
        long long mid = lo + (hiT - lo) / 2;
        if (sweep(mid) <= 2 * C) {
            hiT = mid;
        } else {
            lo = mid;
        }
    }
    long long reach = sweep(hiT);
    double xStar = reach / 2.0;
    double tStar = hiT / 2.0;
    return vector<double>{xStar, tStar};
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

        int m = stoi(first_multiple_input[1]);

        int k = stoi(first_multiple_input[2]);

        vector<vector<int>> roads(m);

        for (int i = 0; i < m; i++) {
            roads[i].resize(3);

            string roads_row_temp_temp;
            getline(cin, roads_row_temp_temp);

            vector<string> roads_row_temp = split(rtrim(roads_row_temp_temp));

            for (int j = 0; j < 3; j++) {
                int roads_row_item = stoi(roads_row_temp[j]);

                roads[i][j] = roads_row_item;
            }
        }

        vector<double> result = solve(n, k, roads);

        fout << fixed << setprecision(5);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << " ";
            }
        }

        fout << "\n";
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
