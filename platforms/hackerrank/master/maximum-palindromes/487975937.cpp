#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

const long long MOD = 1000000007LL;
vector<vector<int>> prefix;
vector<long long> factorial;
vector<long long> invFactorial;

/*
 * Complete the 'initialize' function below.
 *
 * The function accepts STRING s as parameter.
 */

void initialize(string s) {
    int n = s.size();
    prefix.assign(n + 1, vector<int>(26, 0));
    for (int i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i];
        prefix[i + 1][s[i] - 'a']++;
    }
    int maxPairs = n / 2;
    factorial.assign(maxPairs + 1, 1);
    for (int i = 1; i <= maxPairs; i++) {
        factorial[i] = factorial[i - 1] * i % MOD;
    }
    invFactorial.assign(maxPairs + 1, 1);
    long long base = factorial[maxPairs];
    long long exponent = MOD - 2;
    long long inverse = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1) {
            inverse = inverse * base % MOD;
        }
        base = base * base % MOD;
        exponent /= 2;
    }
    invFactorial[maxPairs] = inverse;
    for (int i = maxPairs; i > 0; i--) {
        invFactorial[i - 1] = invFactorial[i] * i % MOD;
    }
}

/*
 * Complete the 'answerQuery' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER l
 *  2. INTEGER r
 */

int answerQuery(int l, int r) {
    int counts[26];
    int pairs = 0;
    int oddCount = 0;
    for (int c = 0; c < 26; c++) {
        counts[c] = prefix[r][c] - prefix[l - 1][c];
        pairs += counts[c] / 2;
        if (counts[c] % 2 == 1) {
            oddCount++;
        }
    }
    long long result = factorial[pairs];
    for (int c = 0; c < 26; c++) {
        result = result * invFactorial[counts[c] / 2] % MOD;
    }
    if (oddCount > 0) {
        result = result * oddCount % MOD;
    }
    return (int) result;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    initialize(s);

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int l = stoi(first_multiple_input[0]);

        int r = stoi(first_multiple_input[1]);

        int result = answerQuery(l, r);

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
