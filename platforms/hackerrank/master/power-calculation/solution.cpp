#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

long long pow_mod(long long base, long long exp) {
    long long result = 1;
    base %= 100;
    while (exp > 0) {
        if (exp & 1LL) result = result * base % 100;
        base = base * base % 100;
        exp >>= 1LL;
    }
    return result;
}

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. LONG_INTEGER k
 *  2. LONG_INTEGER n
 */

string solve(long k, long n) {
    // For n >= 2, r^n mod 100 has period 20 in n for every residue r,
    // so a full block of 100 consecutive bases depends only on n mod 20.
    long long n_rep = 2 + (n - 2) % 20;
    long long cycle_sum = 0;
    for (int r = 0; r < 100; ++r) {
        cycle_sum = (cycle_sum + pow_mod(r, n_rep)) % 100;
    }
    long long answer = (k / 100) % 100 * cycle_sum % 100;
    for (long long r = 1; r <= k % 100; ++r) {
        answer = (answer + pow_mod(r, n)) % 100;
    }
    string result = to_string(answer);
    if (result.size() == 1) result = "0" + result;
    return result;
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

        long k = stol(first_multiple_input[0]);

        long n = stol(first_multiple_input[1]);

        string result = solve(k, n);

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
