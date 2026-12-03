#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);

    // hackonacci parity has period 7: it is odd exactly for indices
    // congruent to 0, 1, 3, 6 (mod 7). Hence cell (i, j), 1-indexed,
    // is Y exactly when (i * j) % 7 is 0, 1 or 6.
    vector<vector<char>> cell(n, vector<char>(n, 0));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            int r = (i * j) % 7;
            cell[i - 1][j - 1] = (r == 0 || r == 1 || r == 6) ? 1 : 0;
        }
    }

    long long diff[4] = {0, 0, 0, 0};
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (cell[i][j] != cell[n - 1 - j][i]) diff[1]++;        // 90 degrees
            if (cell[i][j] != cell[n - 1 - i][n - 1 - j]) diff[2]++; // 180 degrees
            if (cell[i][j] != cell[j][n - 1 - i]) diff[3]++;        // 270 degrees
        }
    }

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string angle_temp;
        getline(cin, angle_temp);

        long long angle = stoll(ltrim(rtrim(angle_temp)));

        long long turns = ((angle / 90) % 4 + 4) % 4;
        cout << diff[turns] << "\n";
    }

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
