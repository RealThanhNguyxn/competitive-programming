#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'stoneDivision' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. LONG_INTEGER n
 *  2. LONG_INTEGER_ARRAY s
 */

string stoneDivision(long n, vector<long> s) {
    map<long, int> memo;
    function<int(long)> grundy = [&](long x) -> int {
        auto it = memo.find(x);
        if (it != memo.end()) {
            return it->second;
        }
        bool seen[32] = {};
        for (int i = 0; i < (int)s.size(); i++) {
            if (x % s[i] == 0) {
                int child = grundy(x / s[i]);
                int val = (s[i] % 2 == 1) ? child : 0;
                if (val < 32) {
                    seen[val] = true;
                }
            }
        }
        int g = 0;
        while (g < 32 && seen[g]) {
            g++;
        }
        memo[x] = g;
        return g;
    };
    if (grundy(n) != 0) {
        return "First";
    }
    return "Second";

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    long n = stol(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    string s_temp_temp;
    getline(cin, s_temp_temp);

    vector<string> s_temp = split(rtrim(s_temp_temp));

    vector<long> s(m);

    for (int i = 0; i < m; i++) {
        long s_item = stol(s_temp[i]);

        s[i] = s_item;
    }

    string result = stoneDivision(n, s);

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
