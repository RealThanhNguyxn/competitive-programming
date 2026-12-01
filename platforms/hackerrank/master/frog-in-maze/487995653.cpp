#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

vector<string> mazeRows;
vector<array<int, 4>> mazeTunnels;



int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int k = stoi(first_multiple_input[2]);

    for (int n_itr = 0; n_itr < n; n_itr++) {
        string row;
        getline(cin, row);

        mazeRows.push_back(row);
    }

    for (int k_itr = 0; k_itr < k; k_itr++) {
        string second_multiple_input_temp;
        getline(cin, second_multiple_input_temp);

        vector<string> second_multiple_input = split(rtrim(second_multiple_input_temp));

        int i1 = stoi(second_multiple_input[0]);

        int j1 = stoi(second_multiple_input[1]);

        int i2 = stoi(second_multiple_input[2]);

        int j2 = stoi(second_multiple_input[3]);

        mazeTunnels.push_back({i1, j1, i2, j2});
    }

    int R = (int)mazeRows.size();
    int C = (int)mazeRows[0].size();
    int N = R * C;
    vector<int> partner(N, -1);
    for (size_t t = 0; t < mazeTunnels.size(); t++) {
        int a = (mazeTunnels[t][0] - 1) * C + (mazeTunnels[t][1] - 1);
        int b = (mazeTunnels[t][2] - 1) * C + (mazeTunnels[t][3] - 1);
        partner[a] = b;
        partner[b] = a;
    }
    int start = -1;
    vector<int> deg(N, 0);
    vector<int> exitCnt(N, 0);
    vector<vector<int>> dests(N);
    vector<vector<int>> rev(N);
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            char ch = mazeRows[i][j];
            if (ch != 'A' && ch != 'O') {
                continue;
            }
            int cell = i * C + j;
            if (ch == 'A') {
                start = cell;
            }
            for (int d = 0; d < 4; d++) {
                int ni = i + dr[d];
                int nj = j + dc[d];
                if (ni < 0 || ni >= R || nj < 0 || nj >= C) {
                    continue;
                }
                char nch = mazeRows[ni][nj];
                if (nch == '#') {
                    continue;
                }
                deg[cell]++;
                if (nch == '%') {
                    exitCnt[cell]++;
                } else if (nch == 'A' || nch == 'O') {
                    int nb = ni * C + nj;
                    int dst = partner[nb] >= 0 ? partner[nb] : nb;
                    dests[cell].push_back(dst);
                    rev[dst].push_back(cell);
                }
            }
        }
    }
    vector<int> canExit(N, 0);
    queue<int> q;
    for (int cell = 0; cell < N; cell++) {
        if (exitCnt[cell] > 0) {
            canExit[cell] = 1;
            q.push(cell);
        }
    }
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (size_t t = 0; t < rev[cur].size(); t++) {
            int pre = rev[cur][t];
            if (!canExit[pre]) {
                canExit[pre] = 1;
                q.push(pre);
            }
        }
    }
    double answer = 0.0;
    if (start >= 0 && canExit[start]) {
        vector<int> reach(N, 0);
        queue<int> rq;
        reach[start] = 1;
        rq.push(start);
        while (!rq.empty()) {
            int cur = rq.front();
            rq.pop();
            for (size_t t = 0; t < dests[cur].size(); t++) {
                int dst = dests[cur][t];
                if (!reach[dst]) {
                    reach[dst] = 1;
                    rq.push(dst);
                }
            }
        }
        vector<int> idx(N, -1);
        int S = 0;
        for (int cell = 0; cell < N; cell++) {
            if (canExit[cell] && reach[cell]) {
                idx[cell] = S++;
            }
        }
        int W = S + 1;
        vector<double> mat(S * W, 0.0);
        for (int cell = 0; cell < N; cell++) {
            if (idx[cell] < 0) {
                continue;
            }
            int r = idx[cell];
            mat[r * W + r] = 1.0;
            mat[r * W + S] = (double)exitCnt[cell] / deg[cell];
            for (size_t t = 0; t < dests[cell].size(); t++) {
                int dst = dests[cell][t];
                if (idx[dst] >= 0) {
                    mat[r * W + idx[dst]] -= 1.0 / deg[cell];
                }
            }
        }
        for (int col = 0; col < S; col++) {
            int piv = col;
            for (int r = col + 1; r < S; r++) {
                if (fabs(mat[r * W + col]) > fabs(mat[piv * W + col])) {
                    piv = r;
                }
            }
            if (piv != col) {
                for (int cc = col; cc <= S; cc++) {
                    swap(mat[piv * W + cc], mat[col * W + cc]);
                }
            }
            for (int r = col + 1; r < S; r++) {
                double factor = mat[r * W + col] / mat[col * W + col];
                if (fabs(factor) < 1e-15) {
                    continue;
                }
                for (int cc = col; cc <= S; cc++) {
                    mat[r * W + cc] -= factor * mat[col * W + cc];
                }
            }
        }
        vector<double> sol(S, 0.0);
        for (int r = S - 1; r >= 0; r--) {
            double sum = mat[r * W + S];
            for (int cc = r + 1; cc < S; cc++) {
                sum -= mat[r * W + cc] * sol[cc];
            }
            sol[r] = sum / mat[r * W + r];
        }
        answer = sol[idx[start]];
    }
    cout << fixed << setprecision(10) << answer << "\n";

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
