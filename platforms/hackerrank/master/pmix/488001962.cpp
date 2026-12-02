#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'pmix' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING s
 *  2. INTEGER k
 */

string pmix(string s, int k) {
    string clean = "";
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == 'A' || s[i] == 'B' || s[i] == 'C' || s[i] == 'D') {
            clean += s[i];
        }
    }
    s = clean;
    int n = (int)s.size();
    vector<int> a(n, 0);
    for (int i = 0; i < n; i++) {
        if (s[i] == 'A') {
            a[i] = 0;
        } else if (s[i] == 'B') {
            a[i] = 1;
        } else if (s[i] == 'C') {
            a[i] = 2;
        } else {
            a[i] = 3;
        }
    }
    int bit = 0;
    int kk = k;
    while (kk > 0) {
        if (kk & 1) {
            long long shift = (1LL << bit) % n;
            vector<int> b(n, 0);
            for (int i = 0; i < n; i++) {
                b[i] = a[i] ^ a[(i + shift) % n];
            }
            a = b;
        }
        kk >>= 1;
        bit++;
    }
    string result = "";
    for (int i = 0; i < n; i++) {
        if (a[i] == 0) {
            result += 'A';
        } else if (a[i] == 1) {
            result += 'B';
        } else if (a[i] == 2) {
            result += 'C';
        } else {
            result += 'D';
        }
    }
    return result;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    string s;
    getline(cin, s);

    string result = pmix(s, k);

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
