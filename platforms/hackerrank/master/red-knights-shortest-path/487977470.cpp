#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'printShortestPath' function below.
 *
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER i_start
 *  3. INTEGER j_start
 *  4. INTEGER i_end
 *  5. INTEGER j_end
 */

void printShortestPath(int n, int i_start, int j_start, int i_end, int j_end) {
    int di[6] = {-2, -2, 0, 2, 2, 0};
    int dj[6] = {-1, 1, 2, 1, -1, -2};
    string names[6] = {"UL", "UR", "R", "LR", "LL", "L"};
    vector<vector<int>> dist(n, vector<int>(n, -1));
    vector<vector<int>> parentI(n, vector<int>(n, -1));
    vector<vector<int>> parentJ(n, vector<int>(n, -1));
    vector<vector<string>> moveName(n, vector<string>(n, ""));
    queue<pair<int, int>> q;
    dist[i_start][j_start] = 0;
    q.push(make_pair(i_start, j_start));
    while (!q.empty()) {
        pair<int, int> current = q.front();
        q.pop();
        int x = current.first;
        int y = current.second;
        if (x == i_end && y == j_end) {
            break;
        }
        for (int d = 0; d < 6; d++) {
            int nx = x + di[d];
            int ny = y + dj[d];
            if (nx >= 0 && nx < n && ny >= 0 && ny < n && dist[nx][ny] == -1) {
                dist[nx][ny] = dist[x][y] + 1;
                parentI[nx][ny] = x;
                parentJ[nx][ny] = y;
                moveName[nx][ny] = names[d];
                q.push(make_pair(nx, ny));
            }
        }
    }
    if (dist[i_end][j_end] == -1) {
        cout << "Impossible" << endl;
        return;
    }
    vector<string> path;
    int cx = i_end;
    int cy = j_end;
    while (cx != i_start || cy != j_start) {
        path.push_back(moveName[cx][cy]);
        int px = parentI[cx][cy];
        int py = parentJ[cx][cy];
        cx = px;
        cy = py;
    }
    reverse(path.begin(), path.end());
    cout << path.size() << endl;
    for (int i = 0; i < (int) path.size(); i++) {
        if (i > 0) {
            cout << " ";
        }
        cout << path[i];
    }
    cout << endl;
}

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int i_start = stoi(first_multiple_input[0]);

    int j_start = stoi(first_multiple_input[1]);

    int i_end = stoi(first_multiple_input[2]);

    int j_end = stoi(first_multiple_input[3]);

    printShortestPath(n, i_start, j_start, i_end, j_end);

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
