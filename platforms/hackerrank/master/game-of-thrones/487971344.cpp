#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'gameOfThrones' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING s as parameter.
 */

string gameOfThrones(string s) {
    vector<int> freq(26, 0);
    int n = s.size();
    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
    }
    int oddCount = 0;
    for (int c = 0; c < 26; c++) {
        if (freq[c] % 2 == 1) {
            oddCount++;
        }
    }
    if (oddCount <= 1) {
        return "YES";
    }
    return "NO";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    string result = gameOfThrones(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
