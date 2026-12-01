#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'brickTiling' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING_ARRAY grid as parameter.
 */

int brickTiling(vector<string> grid) {
    const long long MOD = 1000000007LL;
    int N = (int)grid.size();
    int M = (int)grid[0].size();
    if (N < M) {
        vector<string> ng(M, string(N, '.'));
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                ng[j][i] = grid[i][j];
            }
        }
        grid = ng;
        swap(N, M);
    }
    int empty = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (grid[i][j] == '.') {
                empty++;
            }
        }
    }
    if (empty % 4 != 0) {
        return 0;
    }
    int shapes[8][4][2] = {
        {{0, 0}, {1, 0}, {2, 0}, {2, 1}},
        {{0, 0}, {1, 0}, {2, 0}, {2, -1}},
        {{0, 0}, {0, 1}, {1, 0}, {2, 0}},
        {{0, 0}, {0, 1}, {1, 1}, {2, 1}},
        {{0, 0}, {0, 1}, {0, 2}, {1, 0}},
        {{0, 0}, {0, 1}, {0, 2}, {1, 2}},
        {{0, 0}, {1, 0}, {1, 1}, {1, 2}},
        {{0, 0}, {1, -2}, {1, -1}, {1, 0}}
    };
    int total = N * M;
    vector<vector<int>> place(total);
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            int pos = r * M + c;
            for (int s = 0; s < 8; s++) {
                int mask = 0;
                bool ok = true;
                for (int k = 0; k < 4; k++) {
                    int nr = r + shapes[s][k][0];
                    int nc = c + shapes[s][k][1];
                    if (nr < 0 || nr >= N || nc < 0 || nc >= M) {
                        ok = false;
                        break;
                    }
                    if (grid[nr][nc] != '.') {
                        ok = false;
                        break;
                    }
                    mask |= 1 << (shapes[s][k][0] * M + shapes[s][k][1]);
                }
                if (ok) {
                    place[pos].push_back(mask);
                }
            }
        }
    }
    int W = 2 * M + 2;
    int S = 1 << W;
    vector<long long> cur(S, 0);
    vector<long long> nxt(S, 0);
    vector<int> seen(S, 0);
    vector<int> activeCur;
    vector<int> activeNxt;
    activeCur.push_back(0);
    cur[0] = 1;
    int stamp = 1;
    for (int pos = 0; pos < total; pos++) {
        activeNxt.clear();
        stamp++;
        int r = pos / M;
        int c = pos % M;
        bool blocked = (grid[r][c] == '#');
        for (int idx = 0; idx < (int)activeCur.size(); idx++) {
            int mask = activeCur[idx];
            long long val = cur[mask];
            if (val == 0) {
                continue;
            }
            if (blocked || (mask & 1)) {
                if (blocked && (mask & 1)) {
                    continue;
                }
                int nm = mask >> 1;
                if (seen[nm] != stamp) {
                    seen[nm] = stamp;
                    activeNxt.push_back(nm);
                    nxt[nm] = 0;
                }
                nxt[nm] += val;
                if (nxt[nm] >= MOD) {
                    nxt[nm] -= MOD;
                }
            } else {
                for (int pi = 0; pi < (int)place[pos].size(); pi++) {
                    int pm = place[pos][pi];
                    if (mask & pm) {
                        continue;
                    }
                    int nm = (mask | pm) >> 1;
                    if (seen[nm] != stamp) {
                        seen[nm] = stamp;
                        activeNxt.push_back(nm);
                        nxt[nm] = 0;
                    }
                    nxt[nm] += val;
                    if (nxt[nm] >= MOD) {
                        nxt[nm] -= MOD;
                    }
                }
            }
        }
        for (int idx = 0; idx < (int)activeCur.size(); idx++) {
            cur[activeCur[idx]] = 0;
        }
        cur.swap(nxt);
        activeCur.swap(activeNxt);
    }
    return (int)cur[0];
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

        vector<string> grid(n);

        for (int i = 0; i < n; i++) {
            string grid_item;
            getline(cin, grid_item);

            grid[i] = grid_item;
        }

        int result = brickTiling(grid);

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
