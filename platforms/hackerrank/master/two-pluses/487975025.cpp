#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'twoPluses' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING_ARRAY grid as parameter.
 */

int twoPluses(vector<string> grid) {
    int n = grid.size();
    int m = grid[0].size();
    vector<int> centerRow;
    vector<int> centerCol;
    vector<int> radius;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] != 'G') {
                continue;
            }
            int r = 0;
            while (i - r >= 0 && i + r < n && j - r >= 0 && j + r < m && grid[i - r][j] == 'G' && grid[i + r][j] == 'G' && grid[i][j - r] == 'G' && grid[i][j + r] == 'G') {
                centerRow.push_back(i);
                centerCol.push_back(j);
                radius.push_back(r);
                r++;
            }
        }
    }
    int count = centerRow.size();
    int best = 0;
    for (int a = 0; a < count; a++) {
        for (int b = a + 1; b < count; b++) {
            bool overlap = false;
            for (int d = -radius[a]; d <= radius[a] && !overlap; d++) {
                int x1 = centerRow[a] + d;
                int y1 = centerCol[a];
                int x2 = centerRow[a];
                int y2 = centerCol[a] + d;
                bool inB1 = (x1 == centerRow[b] && abs(y1 - centerCol[b]) <= radius[b]) || (y1 == centerCol[b] && abs(x1 - centerRow[b]) <= radius[b]);
                bool inB2 = (x2 == centerRow[b] && abs(y2 - centerCol[b]) <= radius[b]) || (y2 == centerCol[b] && abs(x2 - centerRow[b]) <= radius[b]);
                if (inB1 || inB2) {
                    overlap = true;
                }
            }
            if (!overlap) {
                int areaA = 4 * radius[a] + 1;
                int areaB = 4 * radius[b] + 1;
                best = max(best, areaA * areaB);
            }
        }
    }
    return best;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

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

    int result = twoPluses(grid);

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
