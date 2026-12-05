#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'lanParty' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY games
 *  2. 2D_INTEGER_ARRAY wires
 *  3. INTEGER m
 */

vector<int> lanParty(vector<int> games, vector<vector<int>> wires, int m) {
    int n = (int)games.size();
    vector<int> ans(m, -1);
    vector<int> groupSize(m, 0);
    for (int i = 0; i < n; i++) {
        groupSize[games[i] - 1]++;
    }
    for (int g = 0; g < m; g++) {
        if (groupSize[g] == 1) {
            ans[g] = 0;
        }
    }
    vector<int> compCount = groupSize;
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);
    vector<int> compSize(n, 1);
    vector<unordered_set<int>> compGames(n);
    for (int i = 0; i < n; i++) {
        compGames[i].insert(games[i] - 1);
    }
    function<int(int)> find = [&](int x) {
        int r = x;
        while (parent[r] != r) {
            r = parent[r];
        }
        while (parent[x] != r) {
            int nxt = parent[x];
            parent[x] = r;
            x = nxt;
        }
        return r;
    };
    for (size_t wi = 0; wi < wires.size(); wi++) {
        int u = wires[wi][0] - 1;
        int v = wires[wi][1] - 1;
        int ru = find(u);
        int rv = find(v);
        if (ru == rv) {
            continue;
        }
        if (compSize[ru] < compSize[rv]) {
            swap(ru, rv);
        }
        parent[rv] = ru;
        compSize[ru] += compSize[rv];
        for (int g : compGames[rv]) {
            if (compGames[ru].count(g)) {
                compCount[g]--;
                if (compCount[g] == 1 && ans[g] == -1) {
                    ans[g] = (int)wi + 1;
                }
            } else {
                compGames[ru].insert(g);
            }
        }
        compGames[rv].clear();
    }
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

    int q = stoi(first_multiple_input[2]);

    string games_temp_temp;
    getline(cin, games_temp_temp);

    vector<string> games_temp = split(rtrim(games_temp_temp));

    vector<int> games(n);

    for (int i = 0; i < n; i++) {
        int games_item = stoi(games_temp[i]);

        games[i] = games_item;
    }

    vector<vector<int>> wires(q);

    for (int i = 0; i < q; i++) {
        wires[i].resize(2);

        string wires_row_temp_temp;
        getline(cin, wires_row_temp_temp);

        vector<string> wires_row_temp = split(rtrim(wires_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int wires_row_item = stoi(wires_row_temp[j]);

            wires[i][j] = wires_row_item;
        }
    }

    vector<int> result = lanParty(games, wires, m);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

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
