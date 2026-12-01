#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'knightlOnAChessboard' function below.
 *
 * The function is expected to return a 2D_INTEGER_ARRAY.
 * The function accepts INTEGER n as parameter.
 */

vector<vector<int>> knightlOnAChessboard(int n) {
    vector<vector<int>> answer(n - 1, vector<int>(n - 1, -1));
    int dx[8];
    int dy[8];
    for (int a = 1; a < n; a++) {
        for (int b = 1; b < n; b++) {
            dx[0] = a;
            dy[0] = b;
            dx[1] = a;
            dy[1] = -b;
            dx[2] = -a;
            dy[2] = b;
            dx[3] = -a;
            dy[3] = -b;
            dx[4] = b;
            dy[4] = a;
            dx[5] = b;
            dy[5] = -a;
            dx[6] = -b;
            dy[6] = a;
            dx[7] = -b;
            dy[7] = -a;
            vector<vector<int>> dist(n, vector<int>(n, -1));
            queue<pair<int, int>> q;
            dist[0][0] = 0;
            q.push(make_pair(0, 0));
            while (!q.empty()) {
                pair<int, int> current = q.front();
                q.pop();
                int x = current.first;
                int y = current.second;
                for (int d = 0; d < 8; d++) {
                    int nx = x + dx[d];
                    int ny = y + dy[d];
                    if (nx >= 0 && nx < n && ny >= 0 && ny < n && dist[nx][ny] == -1) {
                        dist[nx][ny] = dist[x][y] + 1;
                        q.push(make_pair(nx, ny));
                    }
                }
            }
            answer[a - 1][b - 1] = dist[n - 1][n - 1];
        }
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> result = knightlOnAChessboard(n);

    for (int i = 0; i < result.size(); i++) {
        for (int j = 0; j < result[i].size(); j++) {
            fout << result[i][j];

            if (j != result[i].size() - 1) {
                fout << " ";
            }
        }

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
