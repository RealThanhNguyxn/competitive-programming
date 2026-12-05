#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'countLuck' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING_ARRAY matrix
 *  2. INTEGER k
 */

string countLuck(vector<string> matrix, int k) {
    int n = matrix.size();
    int m = matrix[0].size();
    int startX = -1;
    int startY = -1;
    int endX = -1;
    int endY = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (matrix[i][j] == 'M') {
                startX = i;
                startY = j;
            }
            if (matrix[i][j] == '*') {
                endX = i;
                endY = j;
            }
        }
    }
    vector<vector<int>> parentX(n, vector<int>(m, -1));
    vector<vector<int>> parentY(n, vector<int>(m, -1));
    vector<vector<int>> visited(n, vector<int>(m, 0));
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    queue<pair<int, int>> q;
    visited[startX][startY] = 1;
    q.push(make_pair(startX, startY));
    while (!q.empty()) {
        pair<int, int> current = q.front();
        q.pop();
        int x = current.first;
        int y = current.second;
        if (x == endX && y == endY) {
            break;
        }
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && matrix[nx][ny] != 'X' && !visited[nx][ny]) {
                visited[nx][ny] = 1;
                parentX[nx][ny] = x;
                parentY[nx][ny] = y;
                q.push(make_pair(nx, ny));
            }
        }
    }
    vector<pair<int, int>> path;
    int cx = endX;
    int cy = endY;
    while (cx != -1) {
        path.push_back(make_pair(cx, cy));
        int px = parentX[cx][cy];
        int py = parentY[cx][cy];
        cx = px;
        cy = py;
    }
    reverse(path.begin(), path.end());
    int decisions = 0;
    for (int i = 0; i + 1 < (int) path.size(); i++) {
        int x = path[i].first;
        int y = path[i].second;
        int options = 0;
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && matrix[nx][ny] != 'X') {
                if (i > 0 && nx == path[i - 1].first && ny == path[i - 1].second) {
                    continue;
                }
                options++;
            }
        }
        if (options > 1) {
            decisions++;
        }
    }
    if (decisions == k) {
        return "Impressed";
    }
    return "Oops!";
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

        vector<string> matrix(n);

        for (int i = 0; i < n; i++) {
            string matrix_item;
            getline(cin, matrix_item);

            matrix[i] = matrix_item;
        }

        string k_temp;
        getline(cin, k_temp);

        int k = stoi(ltrim(rtrim(k_temp)));

        string result = countLuck(matrix, k);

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
