#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'towerBreakers' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts LONG_INTEGER n as parameter.
 */

int towerBreakers(long n) {
    static vector<long long> best;
    if (best.empty()) {
        const long long limit = (long long)4e18;
        best.assign(4, 1);
        while (best.back() < (long long)1e18) {
            int c = best.size();
            __int128 sum = 0;
            for (int k = 1; k * k <= c; k++) {
                sum += best[c - k * k];
            }
            long long val = sum > limit ? limit : (long long)sum;
            best.push_back(val);
        }
    }
    for (int c = 0; c < (int)best.size(); c++) {
        if (best[c] >= n) {
            return c;
        }
    }
    return (int)best.size() - 1;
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

        long n = stol(ltrim(rtrim(n_temp)));

        int result = towerBreakers(n);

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
