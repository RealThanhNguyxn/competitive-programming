#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'jumpingRooks' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. STRING_ARRAY board
 */

int jumpingRooks(int k, vector<string> board) {
    int n = (int)board.size();
    vector<vector<int>> rowId(n, vector<int>(n, -1));
    vector<vector<int>> colId(n, vector<int>(n, -1));
    vector<int> rowLen;
    vector<int> colLen;
    for (int i = 0; i < n; i++) {
        int j = 0;
        while (j < n) {
            if (board[i][j] == '#') {
                j++;
                continue;
            }
            int id = (int)rowLen.size();
            int len = 0;
            while (j < n && board[i][j] != '#') {
                rowId[i][j] = id;
                len++;
                j++;
            }
            rowLen.push_back(len);
        }
    }
    for (int j = 0; j < n; j++) {
        int i = 0;
        while (i < n) {
            if (board[i][j] == '#') {
                i++;
                continue;
            }
            int id = (int)colLen.size();
            int len = 0;
            while (i < n && board[i][j] != '#') {
                colId[i][j] = id;
                len++;
                i++;
            }
            colLen.push_back(len);
        }
    }
    int R = (int)rowLen.size();
    int C = (int)colLen.size();
    int V = R + C + 2;
    int SRC = 0;
    int SNK = V - 1;
    struct Edge {
        int to;
        int rev;
        int cap;
        int cost;
    };
    vector<vector<Edge>> g(V);
    auto addEdge = [&](int u, int v, int cap, int cost) {
        Edge a;
        a.to = v;
        a.rev = (int)g[v].size();
        a.cap = cap;
        a.cost = cost;
        Edge b;
        b.to = u;
        b.rev = (int)g[u].size();
        b.cap = 0;
        b.cost = -cost;
        g[u].push_back(a);
        g[v].push_back(b);
    };
    for (int i = 0; i < R; i++) {
        for (int t = 0; t < rowLen[i]; t++) {
            addEdge(SRC, 1 + i, 1, t);
        }
    }
    for (int j = 0; j < C; j++) {
        for (int t = 0; t < colLen[j]; t++) {
            addEdge(1 + R + j, SNK, 1, t);
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] != '#') {
                addEdge(1 + rowId[i][j], 1 + R + colId[i][j], 1, 0);
            }
        }
    }
    const int INF = 1000000000;
    vector<int> potential(V, 0);
    vector<int> dist(V, 0);
    vector<int> prevv(V, 0);
    vector<int> preve(V, 0);
    int flow = 0;
    int flowCost = 0;
    while (flow < k) {
        fill(dist.begin(), dist.end(), INF);
        dist[SRC] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push(make_pair(0, SRC));
        while (!pq.empty()) {
            pair<int, int> cur = pq.top();
            pq.pop();
            int d = cur.first;
            int v = cur.second;
            if (dist[v] < d) {
                continue;
            }
            for (size_t ei = 0; ei < g[v].size(); ei++) {
                Edge& e = g[v][ei];
                if (e.cap > 0) {
                    int nd = dist[v] + e.cost + potential[v] - potential[e.to];
                    if (dist[e.to] > nd) {
                        dist[e.to] = nd;
                        prevv[e.to] = v;
                        preve[e.to] = (int)ei;
                        pq.push(make_pair(nd, e.to));
                    }
                }
            }
        }
        if (dist[SNK] == INF) {
            break;
        }
        for (int v = 0; v < V; v++) {
            if (dist[v] < INF) {
                potential[v] += dist[v];
            }
        }
        int d = k - flow;
        for (int v = SNK; v != SRC; v = prevv[v]) {
            d = min(d, g[prevv[v]][preve[v]].cap);
        }
        flow += d;
        flowCost += d * potential[SNK];
        for (int v = SNK; v != SRC; v = prevv[v]) {
            Edge& e = g[prevv[v]][preve[v]];
            e.cap -= d;
            g[v][e.rev].cap += d;
        }
    }
    return flowCost;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    vector<string> board(n);

    for (int i = 0; i < n; i++) {
        string board_item;
        getline(cin, board_item);

        board[i] = board_item;
    }

    int result = jumpingRooks(k, board);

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
