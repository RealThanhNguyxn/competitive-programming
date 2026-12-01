#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'journeyScheduling' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY roads
 *  3. 2D_INTEGER_ARRAY journeys
 */

vector<long> journeyScheduling(int n, vector<vector<int>> roads, vector<vector<int>> journeys) {
    vector<vector<int>> adj(n + 1);
    for (size_t i = 0; i < roads.size(); i++) {
        int u = roads[i][0];
        int v = roads[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    auto bfs = [&](int src, vector<int> &dist) {
        dist.assign(n + 1, -1);
        queue<int> q;
        dist[src] = 0;
        q.push(src);
        int far = src;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            far = u;
            for (size_t i = 0; i < adj[u].size(); i++) {
                int w = adj[u][i];
                if (dist[w] == -1) {
                    dist[w] = dist[u] + 1;
                    q.push(w);
                }
            }
        }
        return far;
    };
    vector<int> distTmp;
    int A = bfs(1, distTmp);
    vector<int> distA;
    int B = bfs(A, distA);
    vector<int> distB;
    bfs(B, distB);
    long long D = distA[B];
    vector<long> answer;
    for (size_t i = 0; i < journeys.size(); i++) {
        int V = journeys[i][0];
        long long K = journeys[i][1];
        long long ecc = max(distA[V], distB[V]);
        long long total = ecc + (K - 1) * D;
        answer.push_back((long)total);
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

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

    vector<vector<int>> journeys(m);

    for (int i = 0; i < m; i++) {
        journeys[i].resize(2);

        string journeys_row_temp_temp;
        getline(cin, journeys_row_temp_temp);

        vector<string> journeys_row_temp = split(rtrim(journeys_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int journeys_row_item = stoi(journeys_row_temp[j]);

            journeys[i][j] = journeys_row_item;
        }
    }

    vector<long> result = journeyScheduling(n, roads, journeys);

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
