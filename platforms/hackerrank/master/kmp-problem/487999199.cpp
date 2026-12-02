#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'kmp' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts INTEGER_ARRAY x as parameter.
 */

string kmp(vector<int> x) {
    int first = -1;
    int distinct = 0;
    int cmin = 0;
    for (int c = 0; c < 26; c++) {
        if (x[c] > 0) {
            if (first == -1) {
                first = c;
                cmin = x[c];
            }
            distinct++;
            if (x[c] < cmin) {
                cmin = x[c];
            }
        }
    }
    if (distinct == 1) {
        return string(x[first], char('a' + first));
    }
    int fstar = -1;
    for (int c = 0; c < 26; c++) {
        if (x[c] == cmin) {
            fstar = c;
            break;
        }
    }
    string result;
    if (first == fstar && cmin >= 2) {
        result += char('a' + fstar);
        result += char('a' + fstar);
        string others;
        for (int c = 0; c < 26; c++) {
            if (c != fstar) {
                others += string(x[c], char('a' + c));
            }
        }
        int r = cmin - 2;
        int idx = 0;
        bool prevIsF = true;
        while (r > 0 || idx < (int)others.size()) {
            if (!prevIsF && r > 0) {
                result += char('a' + fstar);
                r--;
                prevIsF = true;
            } else {
                result += others[idx];
                idx++;
                prevIsF = false;
            }
        }
        return result;
    }
    result += char('a' + fstar);
    x[fstar]--;
    for (int c = 0; c < 26; c++) {
        result += string(x[c], char('a' + c));
    }
    return result;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string x_temp_temp;
    getline(cin, x_temp_temp);

    vector<string> x_temp = split(rtrim(x_temp_temp));

    vector<int> x(26);

    for (int i = 0; i < 26; i++) {
        int x_item = stoi(x_temp[i]);

        x[i] = x_item;
    }

    string result = kmp(x);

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
