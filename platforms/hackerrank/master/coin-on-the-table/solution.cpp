#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'coinOnTheTable' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER m
 *  2. INTEGER k
 *  3. STRING_ARRAY board
 */

int coinOnTheTable(int m, int k, vector<string> board) {
    int n = (int)board.size();
    int cols = (int)board[0].size();
    int ti = -1;
    int tj = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < cols; j++) {
            if (board[i][j] == '*') {
                ti = i;
                tj = j;
            }
        }
    }
    if (ti == 0 && tj == 0) {
        return 0;
    }
    const int INF = 1000000000;
    int di[4] = {-1, 1, 0, 0};
    int dj[4] = {0, 0, -1, 1};
    char dc[4] = {'U', 'D', 'L', 'R'};
    vector<vector<int>> cur(n, vector<int>(cols, INF));
    vector<vector<int>> nxt(n, vector<int>(cols, INF));
    cur[0][0] = 0;
    int answer = INF;
    for (int t = 0; t < k; t++) {
        for (int i = 0; i < n; i++) {
            fill(nxt[i].begin(), nxt[i].end(), INF);
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < cols; j++) {
                if (cur[i][j] == INF) {
                    continue;
                }
                for (int d = 0; d < 4; d++) {
                    int ni = i + di[d];
                    int nj = j + dj[d];
                    if (ni < 0 || ni >= n || nj < 0 || nj >= cols) {
                        continue;
                    }
                    int cost = cur[i][j] + (board[i][j] == dc[d] ? 0 : 1);
                    if (cost < nxt[ni][nj]) {
                        nxt[ni][nj] = cost;
                    }
                }
            }
        }
        if (nxt[ti][tj] < answer) {
            answer = nxt[ti][tj];
        }
        if (answer == 0) {
            return 0;
        }
        cur = nxt;
    }
    if (answer == INF) {
        return -1;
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

    vector<string> board(n);

    for (int i = 0; i < n; i++) {
        string board_item;
        getline(cin, board_item);

        board[i] = board_item;
    }

    int result = coinOnTheTable(m, k, board);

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
