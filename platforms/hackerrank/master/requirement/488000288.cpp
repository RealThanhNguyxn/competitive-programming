#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'requirement' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY req
 */

int requirement(int n, vector<vector<int>> req) {
    const int MOD = 1007;
    int full = (1 << n) - 1;
    vector<int> isIdeal(full + 1, 1);
    for (int mask = 0; mask <= full; mask++) {
        for (size_t i = 0; i < req.size(); i++) {
            int x = req[i][0];
            int y = req[i][1];
            if ((mask & (1 << y)) && !(mask & (1 << x))) {
                isIdeal[mask] = 0;
                break;
            }
        }
    }
    vector<int> cur(full + 1, 0);
    for (int mask = 0; mask <= full; mask++) {
        cur[mask] = isIdeal[mask];
    }
    for (int level = 1; level < 10; level++) {
        vector<int> sub = cur;
        for (int bit = 0; bit < n; bit++) {
            for (int mask = 0; mask <= full; mask++) {
                if (mask & (1 << bit)) {
                    sub[mask] += sub[mask ^ (1 << bit)];
                    if (sub[mask] >= MOD) {
                        sub[mask] -= MOD;
                    }
                }
            }
        }
        for (int mask = 0; mask <= full; mask++) {
            cur[mask] = isIdeal[mask] ? sub[mask] : 0;
        }
    }
    return cur[full];

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> req(m);

    for (int i = 0; i < m; i++) {
        req[i].resize(2);

        string req_row_temp_temp;
        getline(cin, req_row_temp_temp);

        vector<string> req_row_temp = split(rtrim(req_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int req_row_item = stoi(req_row_temp[j]);

            req[i][j] = req_row_item;
        }
    }

    int result = requirement(n, req);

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
