#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'kMarsh' function below.
 *
 * The function accepts STRING_ARRAY grid as parameter.
 */

void kMarsh(vector<string> grid) {
    int m = (int)grid.size();
    int n = (int)grid[0].size();
    vector<vector<int>> rowPref(m, vector<int>(n + 1, 0));
    vector<vector<int>> colPref(m + 1, vector<int>(n, 0));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int bad = (grid[i][j] == 'x') ? 1 : 0;
            rowPref[i][j + 1] = rowPref[i][j] + bad;
            colPref[i + 1][j] = colPref[i][j] + bad;
        }
    }
    int best = -1;
    vector<int> goodCols;
    goodCols.reserve(n);
    for (int r1 = 0; r1 < m; r1++) {
        for (int r2 = r1 + 1; r2 < m; r2++) {
            int height = r2 - r1;
            if (2 * (height + n - 1) <= best) {
                continue;
            }
            goodCols.clear();
            for (int c = 0; c < n; c++) {
                if (colPref[r2 + 1][c] - colPref[r1][c] == 0) {
                    goodCols.push_back(c);
                }
            }
            int left = 0;
            for (int right = 0; right < (int)goodCols.size(); right++) {
                int c2 = goodCols[right];
                while (left < right) {
                    int c1 = goodCols[left];
                    bool topOk = (rowPref[r1][c2 + 1] - rowPref[r1][c1] == 0);
                    bool bottomOk = (rowPref[r2][c2 + 1] - rowPref[r2][c1] == 0);
                    if (topOk && bottomOk) {
                        break;
                    }
                    left++;
                }
                if (left < right) {
                    int width = c2 - goodCols[left];
                    best = max(best, 2 * (height + width));
                }
            }
        }
    }
    if (best < 0) {
        cout << "impossible" << "\n";
    } else {
        cout << best << "\n";
    }
}

int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int m = stoi(first_multiple_input[0]);

    int n = stoi(first_multiple_input[1]);

    vector<string> grid(m);

    for (int i = 0; i < m; i++) {
        string grid_item;
        getline(cin, grid_item);

        grid[i] = grid_item;
    }

    kMarsh(grid);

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
