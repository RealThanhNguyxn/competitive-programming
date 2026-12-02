#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY shots
 *  2. 2D_INTEGER_ARRAY players
 */

long long solve(vector<vector<int>> shots, vector<vector<int>> players) {
    int n = shots.size();
    vector<int> starts;
    vector<int> ends;
    starts.reserve(n);
    ends.reserve(n);
    for (int i = 0; i < n; ++i) {
        starts.push_back(shots[i][0]);
        ends.push_back(shots[i][1]);
    }
    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());
    long long total = 0;
    for (size_t i = 0; i < players.size(); ++i) {
        int c = players[i][0];
        int d = players[i][1];
        long long before = lower_bound(ends.begin(), ends.end(), c) - ends.begin();
        long long after = starts.end() - upper_bound(starts.begin(), starts.end(), d);
        total += (long long)n - before - after;
    }
    return total;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> shots(n);

    for (int i = 0; i < n; i++) {
        shots[i].resize(2);

        string shots_row_temp_temp;
        getline(cin, shots_row_temp_temp);

        vector<string> shots_row_temp = split(rtrim(shots_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int shots_row_item = stoi(shots_row_temp[j]);

            shots[i][j] = shots_row_item;
        }
    }

    vector<vector<int>> players(m);

    for (int i = 0; i < m; i++) {
        players[i].resize(2);

        string players_row_temp_temp;
        getline(cin, players_row_temp_temp);

        vector<string> players_row_temp = split(rtrim(players_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int players_row_item = stoi(players_row_temp[j]);

            players[i][j] = players_row_item;
        }
    }

    long long result = solve(shots, players);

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
