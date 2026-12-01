#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'legoBlocks' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 */

int legoBlocks(int n, int m) {
    const long long MOD = 1000000007;
    vector<long long> rowWays(m + 1, 0);
    rowWays[0] = 1;
    for (int w = 1; w <= m; w++) {
        for (int b = 1; b <= 4 && b <= w; b++) {
            rowWays[w] = (rowWays[w] + rowWays[w - b]) % MOD;
        }
    }
    vector<long long> total(m + 1, 0);
    for (int w = 1; w <= m; w++) {
        long long p = 1;
        long long base = rowWays[w];
        int e = n;
        while (e > 0) {
            if (e & 1) {
                p = p * base % MOD;
            }
            base = base * base % MOD;
            e >>= 1;
        }
        total[w] = p;
    }
    vector<long long> solid(m + 1, 0);
    for (int w = 1; w <= m; w++) {
        long long value = total[w];
        for (int k = 1; k < w; k++) {
            value = (value - solid[k] * total[w - k]) % MOD;
        }
        solid[w] = (value + MOD) % MOD;
    }
    return (int)solid[m];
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

        int n = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        int result = legoBlocks(n, m);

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
