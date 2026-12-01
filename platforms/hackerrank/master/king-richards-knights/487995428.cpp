#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'kingRichardKnights' function below.
 *
 * The function is expected to return a 2D_INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER s
 *  3. INTEGER_ARRAY knights
 */

vector<vector<int>> kingRichardKnights(int n, int s, vector<vector<int>> commands, vector<long> knights) {
    vector<long long> vx(s + 1, 0);
    vector<long long> vy(s + 1, 0);
    for (int t = 1; t <= s; t++) {
        long long a = commands[t - 1][0] - 1;
        long long b = commands[t - 1][1] - 1;
        long long d = commands[t - 1][2];
        long long CR = 2 * a + d;
        long long CC = 2 * b + d;
        long long wx = CR - CC;
        long long wy = CC + CR;
        vx[t] = vy[t - 1] + wx;
        vy[t] = -vx[t - 1] + wy;
    }
    vector<vector<int>> ans;
    for (long w : knights) {
        long long R0 = 2 * (w / n);
        long long C0 = 2 * (w % n);
        int lo = -1;
        int hi = s;
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            long long R = R0;
            long long C = C0;
            int rot = mid % 4;
            if (rot == 1) {
                long long tmp = R;
                R = C;
                C = -tmp;
            } else if (rot == 2) {
                R = -R;
                C = -C;
            } else if (rot == 3) {
                long long tmp = R;
                R = -C;
                C = tmp;
            }
            R += vx[mid];
            C += vy[mid];
            long long a = commands[mid][0] - 1;
            long long b = commands[mid][1] - 1;
            long long d = commands[mid][2];
            bool inside = (R >= 2 * a && R <= 2 * (a + d) && C >= 2 * b && C <= 2 * (b + d));
            if (inside) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
        int t = lo + 1;
        long long R = R0;
        long long C = C0;
        int rot = t % 4;
        if (rot == 1) {
            long long tmp = R;
            R = C;
            C = -tmp;
        } else if (rot == 2) {
            R = -R;
            C = -C;
        } else if (rot == 3) {
            long long tmp = R;
            R = -C;
            C = tmp;
        }
        R += vx[t];
        C += vy[t];
        ans.push_back({(int)(R / 2 + 1), (int)(C / 2 + 1)});
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string s_temp;
    getline(cin, s_temp);

    int s = stoi(ltrim(rtrim(s_temp)));

    vector<vector<int>> commands(s);

    for (int i = 0; i < s; i++) {
        commands[i].resize(3);

        string commands_row_temp_temp;
        getline(cin, commands_row_temp_temp);

        vector<string> commands_row_temp = split(rtrim(commands_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int commands_row_item = stoi(commands_row_temp[j]);

            commands[i][j] = commands_row_item;
        }
    }

    string knights_count_temp;
    getline(cin, knights_count_temp);

    int knights_count = stoi(ltrim(rtrim(knights_count_temp)));

    vector<long> knights(knights_count);

    for (int i = 0; i < knights_count; i++) {
        string knights_item_temp;
        getline(cin, knights_item_temp);

        long knights_item = stol(ltrim(rtrim(knights_item_temp)));

        knights[i] = knights_item;
    }

    vector<vector<int>> result = kingRichardKnights(n, s, commands, knights);

    for (size_t i = 0; i < result.size(); i++) {
        for (size_t j = 0; j < result[i].size(); j++) {
            fout << result[i][j];

            if (j != result[i].size() - 1) {
                fout << " ";
            }
        }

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
