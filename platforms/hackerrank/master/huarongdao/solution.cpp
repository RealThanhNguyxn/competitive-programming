#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'huarongdao' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. 2D_INTEGER_ARRAY board
 *  3. 2D_INTEGER_ARRAY queries
 */

vector<int> huarongdao(int k, vector<vector<int>> board, vector<vector<int>> queries) {
    int n = (int)board.size();
    int m = n == 0 ? 0 : (int)board[0].size();
    int cells = n * m;
    vector<int> answers;
    answers.reserve(queries.size());
    if (n == 0 || m == 0) {
        for (int i = 0; i < (int)queries.size(); i++) {
            answers.push_back(-1);
        }
        return answers;
    }
    vector<char> movable(cells, 0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            movable[i * m + j] = board[i][j] == 1 ? 1 : 0;
        }
    }
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    const int opp[4] = {1, 0, 3, 2};
    const int INF_INT = 1000000000;
    vector<int> trans(cells * 16, INF_INT);
    vector<int> vis(cells, 0);
    vector<int> dtmp(cells, 0);
    int curMark = 1;
    int qbuf[8192];
    for (int u = 0; u < cells; u++) {
        if (!movable[u]) {
            continue;
        }
        int ux = u / m;
        int uy = u % m;
        for (int pd = 0; pd < 4; pd++) {
            int ax = ux + dx[pd];
            int ay = uy + dy[pd];
            if (ax < 0 || ax >= n || ay < 0 || ay >= m) {
                continue;
            }
            int a = ax * m + ay;
            if (!movable[a]) {
                continue;
            }
            curMark++;
            if (curMark == INT_MAX) {
                fill(vis.begin(), vis.end(), 0);
                curMark = 1;
            }
            int qh = 0;
            int qt = 0;
            qbuf[qt++] = a;
            vis[a] = curMark;
            dtmp[a] = 0;
            vis[u] = curMark;
            dtmp[u] = -1;
            while (qh < qt) {
                int cur = qbuf[qh++];
                int d = dtmp[cur];
                if (d >= k - 1) {
                    continue;
                }
                int cx = cur / m;
                int cy = cur % m;
                for (int dir = 0; dir < 4; dir++) {
                    int nx = cx + dx[dir];
                    int ny = cy + dy[dir];
                    if (nx < 0 || nx >= n || ny < 0 || ny >= m) {
                        continue;
                    }
                    int nid = nx * m + ny;
                    if (!movable[nid]) {
                        continue;
                    }
                    if (vis[nid] == curMark) {
                        continue;
                    }
                    vis[nid] = curMark;
                    dtmp[nid] = d + 1;
                    if (qt < 8192) {
                        qbuf[qt++] = nid;
                    }
                }
            }
            for (int nd = 0; nd < 4; nd++) {
                int bx = ux + dx[nd];
                int by = uy + dy[nd];
                if (bx < 0 || bx >= n || by < 0 || by >= m) {
                    continue;
                }
                int b = bx * m + by;
                if (!movable[b]) {
                    continue;
                }
                int cost = 1 + k;
                if (b == a) {
                    cost = 1;
                } else if (vis[b] == curMark) {
                    cost = 1 + dtmp[b];
                }
                trans[(u * 4 + pd) * 4 + nd] = cost;
            }
        }
    }
    vector<int> dist(cells * 4, INF_INT);
    vector<int> buckets[17];
    for (int qi = 0; qi < (int)queries.size(); qi++) {
        int ex = queries[qi][0] - 1;
        int ey = queries[qi][1] - 1;
        int sx = queries[qi][2] - 1;
        int sy = queries[qi][3] - 1;
        int tx = queries[qi][4] - 1;
        int ty = queries[qi][5] - 1;
        int start = sx * m + sy;
        int target = tx * m + ty;
        int emptyPos = ex * m + ey;
        if (start == target) {
            answers.push_back(0);
            continue;
        }
        curMark++;
        if (curMark == INT_MAX) {
            fill(vis.begin(), vis.end(), 0);
            curMark = 1;
        }
        int qh = 0;
        int qt = 0;
        qbuf[qt++] = emptyPos;
        vis[emptyPos] = curMark;
        dtmp[emptyPos] = 0;
        vis[start] = curMark;
        dtmp[start] = -1;
        while (qh < qt) {
            int cur = qbuf[qh++];
            int d = dtmp[cur];
            if (d >= k - 1) {
                continue;
            }
            int cx = cur / m;
            int cy = cur % m;
            for (int dir = 0; dir < 4; dir++) {
                int nx = cx + dx[dir];
                int ny = cy + dy[dir];
                if (nx < 0 || nx >= n || ny < 0 || ny >= m) {
                    continue;
                }
                int nid = nx * m + ny;
                if (!movable[nid]) {
                    continue;
                }
                if (vis[nid] == curMark) {
                    continue;
                }
                vis[nid] = curMark;
                dtmp[nid] = d + 1;
                if (qt < 8192) {
                    qbuf[qt++] = nid;
                }
            }
        }
        fill(dist.begin(), dist.end(), INF_INT);
        for (int b = 0; b < 17; b++) {
            buckets[b].clear();
        }
        int inqueue = 0;
        for (int nd = 0; nd < 4; nd++) {
            int vx = sx + dx[nd];
            int vy = sy + dy[nd];
            if (vx < 0 || vx >= n || vy < 0 || vy >= m) {
                continue;
            }
            int v = vx * m + vy;
            if (!movable[v]) {
                continue;
            }
            int costInit = 1 + k;
            if (v == emptyPos) {
                costInit = 1;
            } else if (vis[v] == curMark) {
                costInit = 1 + dtmp[v];
            }
            int nid = v * 4 + opp[nd];
            if (costInit < dist[nid]) {
                dist[nid] = costInit;
                buckets[costInit % 17].push_back(nid);
                inqueue++;
            }
        }
        int ans = -1;
        int curD = 0;
        while (inqueue > 0) {
            vector<int> &bkt = buckets[curD % 17];
            if (bkt.empty()) {
                curD++;
                continue;
            }
            int id = bkt.back();
            bkt.pop_back();
            inqueue--;
            if (dist[id] != curD) {
                continue;
            }
            int u = id / 4;
            int pd = id % 4;
            if (u == target) {
                ans = curD;
                break;
            }
            int ux = u / m;
            int uy = u % m;
            for (int nd = 0; nd < 4; nd++) {
                int vx = ux + dx[nd];
                int vy = uy + dy[nd];
                if (vx < 0 || vx >= n || vy < 0 || vy >= m) {
                    continue;
                }
                int v = vx * m + vy;
                if (!movable[v]) {
                    continue;
                }
                int cost = trans[(u * 4 + pd) * 4 + nd];
                if (cost >= INF_INT) {
                    continue;
                }
                int nid = v * 4 + opp[nd];
                int ndist = curD + cost;
                if (ndist < dist[nid]) {
                    dist[nid] = ndist;
                    buckets[ndist % 17].push_back(nid);
                    inqueue++;
                }
            }
        }
        answers.push_back(ans);
    }
    return answers;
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

    int q = stoi(first_multiple_input[3]);

    vector<vector<int>> board(n);

    for (int i = 0; i < n; i++) {
        board[i].resize(m);

        string board_row_temp_temp;
        getline(cin, board_row_temp_temp);

        vector<string> board_row_temp = split(rtrim(board_row_temp_temp));

        for (int j = 0; j < m; j++) {
            int board_row_item = stoi(board_row_temp[j]);

            board[i][j] = board_row_item;
        }
    }

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(6);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 6; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<int> result = huarongdao(k, board, queries);

    for (int i = 0; i < (int)result.size(); i++) {
        fout << result[i] << "\n";
    }    fout.close();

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
