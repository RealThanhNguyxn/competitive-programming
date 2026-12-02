#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'liars' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY sets
 */

vector<int> liars(int n, vector<vector<int>> sets) {
    int V = n + 1;
    const int INF = 1000000000;
    vector<vector<int>> dist(V, vector<int>(V, INF));
    for (int i = 0; i < V; i++) {
        dist[i][i] = 0;
    }
    for (int i = 1; i <= n; i++) {
        dist[i - 1][i] = min(dist[i - 1][i], 1);
        dist[i][i - 1] = min(dist[i][i - 1], 0);
    }
    for (size_t i = 0; i < sets.size(); i++) {
        int A = sets[i][0];
        int B = sets[i][1];
        int C = sets[i][2];
        dist[A - 1][B] = min(dist[A - 1][B], C);
        dist[B][A - 1] = min(dist[B][A - 1], -C);
    }
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
    vector<int> ans;
    ans.push_back(-dist[n][0]);
    ans.push_back(dist[0][n]);
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> sets(m);

    for (int i = 0; i < m; i++) {
        sets[i].resize(3);

        string sets_row_temp_temp;
        getline(cin, sets_row_temp_temp);

        vector<string> sets_row_temp = split(rtrim(sets_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int sets_row_item = stoi(sets_row_temp[j]);

            sets[i][j] = sets_row_item;
        }
    }

    vector<int> result = liars(n, sets);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << " ";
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
