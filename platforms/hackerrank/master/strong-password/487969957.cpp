#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'minimumNumber' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. STRING password
 */

int minimumNumber(int n, string password) {
    bool hasDigit = false;
    bool hasLower = false;
    bool hasUpper = false;
    bool hasSpecial = false;
    string special = "!@#$%^&*()-+";
    for (int i = 0; i < n; i++) {
        char c = password[i];
        if (c >= '0' && c <= '9') {
            hasDigit = true;
        } else if (c >= 'a' && c <= 'z') {
            hasLower = true;
        } else if (c >= 'A' && c <= 'Z') {
            hasUpper = true;
        } else if (special.find(c) != string::npos) {
            hasSpecial = true;
        }
    }
    int missing = 0;
    if (!hasDigit) {
        missing++;
    }
    if (!hasLower) {
        missing++;
    }
    if (!hasUpper) {
        missing++;
    }
    if (!hasSpecial) {
        missing++;
    }
    int needLength = 0;
    if (n < 6) {
        needLength = 6 - n;
    }
    if (missing > needLength) {
        return missing;
    }
    return needLength;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string password;
    getline(cin, password);

    int answer = minimumNumber(n, password);

    fout << answer << "\n";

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
