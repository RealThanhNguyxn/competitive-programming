#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'isWinning' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. STRING config
 */

string isWinning(int n, string config) {
    static vector<int> grundy;
    if (grundy.empty()) {
        int MAXN = 300;
        grundy.assign(MAXN + 1, 0);
        for (int L = 1; L <= MAXN; L++) {
            vector<char> seen(2048, 0);
            for (int a = 0; a <= L - 1; a++) {
                int v = grundy[a] ^ grundy[L - 1 - a];
                if (v < (int)seen.size()) {
                    seen[v] = 1;
                }
            }
            for (int a = 0; a <= L - 2; a++) {
                int v = grundy[a] ^ grundy[L - 2 - a];
                if (v < (int)seen.size()) {
                    seen[v] = 1;
                }
            }
            int g = 0;
            while (g < (int)seen.size() && seen[g]) {
                g++;
            }
            grundy[L] = g;
        }
    }
    int xorsum = 0;
    int run = 0;
    for (int i = 0; i < (int)config.size(); i++) {
        if (config[i] == 'I') {
            run++;
        } else {
            xorsum ^= grundy[run];
            run = 0;
        }
    }
    xorsum ^= grundy[run];
    if (xorsum != 0) {
        return "WIN";
    }
    return "LOSE";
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

        string config;
        getline(cin, config);

        string result = isWinning(n, config);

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
