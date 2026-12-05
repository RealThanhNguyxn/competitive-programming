#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'superReducedString' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING s as parameter.
 */

string superReducedString(string s) {
    int n = s.size();
    string result;
    for (int i = 0; i < n; i++) {
        if (!result.empty() && result.back() == s[i]) {
            result.pop_back();
        } else {
            result.push_back(s[i]);
        }
    }
    if (result.empty()) {
        return "Empty String";
    }
    return result;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    string result = superReducedString(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
