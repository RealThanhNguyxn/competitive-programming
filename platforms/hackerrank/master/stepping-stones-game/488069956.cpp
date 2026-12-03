#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts LONG_INTEGER n as parameter.
 */

string solve(long n) {
    // After k moves Bob is on block k(k+1)/2, so n is reachable
    // exactly when 8n + 1 is a perfect square.
    __int128 disc = (__int128)8 * n + 1;
    long long s = (long long)sqrt((long double)disc);
    while ((__int128)(s + 1) * (s + 1) <= disc) ++s;
    while ((__int128)s * s > disc) --s;
    if ((__int128)s * s != disc) {
        return "Better Luck Next Time";
    }
    long long moves = (s - 1) / 2;
    return "Go On Bob " + to_string(moves);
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

        string result = solve(n);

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
