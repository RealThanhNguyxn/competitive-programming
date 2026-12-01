#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'squareBoard' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts 2D_INTEGER_ARRAY board as parameter.
 */

string squareBoard(vector<vector<int>> board) {
    int n = board.size();
    vector<vector<int>> pref(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int v = board[i][j];
            int nonPrime = (v == 1 || v == 4 || v == 6 || v == 8 || v == 9) ? 1 : 0;
            pref[i + 1][j + 1] = pref[i][j + 1] + pref[i + 1][j] - pref[i][j] + nonPrime;
        }
    }
    static int memo[30][30][30][30];
    memset(memo, -1, sizeof(memo));
    function<int(int, int, int, int)> solve = [&](int x1, int y1, int x2, int y2) -> int {
        int &res = memo[x1][y1][x2][y2];
        if (res != -1) {
            return res;
        }
        int cnt = pref[x2 + 1][y2 + 1] - pref[x1][y2 + 1] - pref[x2 + 1][y1] + pref[x1][y1];
        if (cnt == 0 || (x1 == x2 && y1 == y2)) {
            res = 0;
            return res;
        }
        bool seen[256] = {false};
        for (int x = x1; x < x2; x++) {
            int g = solve(x1, y1, x, y2) ^ solve(x + 1, y1, x2, y2);
            if (g < 256) {
                seen[g] = true;
            }
        }
        for (int y = y1; y < y2; y++) {
            int g = solve(x1, y1, x2, y) ^ solve(x1, y + 1, x2, y2);
            if (g < 256) {
                seen[g] = true;
            }
        }
        int g = 0;
        while (g < 256 && seen[g]) {
            g++;
        }
        res = g;
        return res;
    };
    int total = solve(0, 0, n - 1, n - 1);
    if (total != 0) {
        return "First";
    }
    return "Second";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        vector<vector<int>> board(n);

        for (int i = 0; i < n; i++) {
            board[i].resize(n);

            string board_row_temp_temp;
            getline(cin, board_row_temp_temp);

            vector<string> board_row_temp = split(rtrim(board_row_temp_temp));

            for (int j = 0; j < n; j++) {
                int board_row_item = stoi(board_row_temp[j]);

                board[i][j] = board_row_item;
            }
        }

        string result = squareBoard(board);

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
