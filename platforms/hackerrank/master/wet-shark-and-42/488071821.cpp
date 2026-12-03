#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

const long long MOD = 1000000007LL;

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts LONG_INTEGER s as parameter.
 */

int solve(long s) {
    // Jelly squares are the even numbers not divisible by 42:
    // 20 of them in each block of 42 consecutive squares.
    // The answer is the position of the s-th jelly square.
    long long block = (s - 1) / 20;
    long long index_in_block = (s - 1) % 20;
    __int128 position = (__int128)block * 42 + 2 * (index_in_block + 1);
    return (int)(position % MOD);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string s_temp;
        getline(cin, s_temp);

        long s = stol(ltrim(rtrim(s_temp)));

        int result = solve(s);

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
