#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'stringReduction' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING s as parameter.
 */

int stringReduction(string s) {
    int cnt[3] = {0, 0, 0};
    for (size_t i = 0; i < s.size(); i++) {
        cnt[s[i] - 'a']++;
    }
    int distinct = 0;
    for (int i = 0; i < 3; i++) {
        if (cnt[i] > 0) {
            distinct++;
        }
    }
    if (distinct == 1) {
        return (int)s.size();
    }
    int p0 = cnt[0] % 2;
    int p1 = cnt[1] % 2;
    int p2 = cnt[2] % 2;
    if (p0 == p1 && p1 == p2) {
        return 2;
    }
    return 1;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string s;
        getline(cin, s);

        int result = stringReduction(s);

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
