#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'chessboardGame' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER x
 *  2. INTEGER y
 */

string chessboardGame(int x, int y) {
    bool win[16][16] = {};
    for (int sum = 2; sum <= 30; sum++) {
        for (int a = 1; a <= 15; a++) {
            int b = sum - a;
            if (b < 1 || b > 15) {
                continue;
            }
            int moves[4][2] = {{a - 2, b + 1}, {a - 2, b - 1}, {a + 1, b - 2}, {a - 1, b - 2}};
            bool winning = false;
            for (int m = 0; m < 4; m++) {
                int nx = moves[m][0];
                int ny = moves[m][1];
                if (nx >= 1 && nx <= 15 && ny >= 1 && ny <= 15 && !win[nx][ny]) {
                    winning = true;
                }
            }
            win[a][b] = winning;
        }
    }
    if (win[x][y]) {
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
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int x = stoi(first_multiple_input[0]);

        int y = stoi(first_multiple_input[1]);

        string result = chessboardGame(x, y);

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
