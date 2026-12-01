#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'shop' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER k
 *  3. STRING_ARRAY centers
 *  4. 2D_INTEGER_ARRAY roads
 */

int shop(int n, int k, vector<string> centers, vector<vector<int>> roads) {
    vector<int> fishMask(n + 1, 0);
    for (int i = 0; i < n; i++) {
        stringstream ss(centers[i]);
        int count;
        ss >> count;
        int mask = 0;
        for (int j = 0; j < count; j++) {
            int type;
            ss >> type;
            mask |= 1 << (type - 1);
        }
        fishMask[i + 1] = mask;
    }
    vector<vector<pair<int, int>>> adjacency(n + 1);
    for (int i = 0; i < (int) roads.size(); i++) {
        int u = roads[i][0];
        int v = roads[i][1];
        int w = roads[i][2];
        adjacency[u].push_back(make_pair(v, w));
        adjacency[v].push_back(make_pair(u, w));
    }
    int fullMask = (1 << k) - 1;
    const int INF = 1000000000;
    vector<vector<int>> dist(n + 1, vector<int>(1 << k, INF));
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    dist[1][fishMask[1]] = 0;
    pq.push(make_pair(0, make_pair(1, fishMask[1])));
    while (!pq.empty()) {
        pair<int, pair<int, int>> current = pq.top();
        pq.pop();
        int d = current.first;
        int node = current.second.first;
        int mask = current.second.second;
        if (d != dist[node][mask]) {
            continue;
        }
        for (int i = 0; i < (int) adjacency[node].size(); i++) {
            int next = adjacency[node][i].first;
            int w = adjacency[node][i].second;
            int nextMask = mask | fishMask[next];
            if (dist[next][nextMask] > d + w) {
                dist[next][nextMask] = d + w;
                pq.push(make_pair(dist[next][nextMask], make_pair(next, nextMask)));
            }
        }
    }
    int answer = INF;
    for (int m1 = 0; m1 <= fullMask; m1++) {
        for (int m2 = 0; m2 <= fullMask; m2++) {
            if ((m1 | m2) == fullMask) {
                int candidate = max(dist[n][m1], dist[n][m2]);
                answer = min(answer, candidate);
            }
        }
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

    int k = stoi(first_multiple_input[2]);

    vector<string> centers(n);

    for (int i = 0; i < n; i++) {
        string centers_item;
        getline(cin, centers_item);

        centers[i] = centers_item;
    }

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

    int res = shop(n, k, centers, roads);

    fout << res << "\n";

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
