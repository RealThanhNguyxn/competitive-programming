#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'playWithWords' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING s as parameter.
 */

int playWithWords(string s) {
    int n = (int)s.size();
    vector<vector<unsigned short>> lps(n, vector<unsigned short>(n, 0));
    for (int i = 0; i < n; i++) {
        lps[i][i] = 1;
    }
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            if (s[i] == s[j]) {
                lps[i][j] = (len == 2) ? 2 : lps[i + 1][j - 1] + 2;
            } else {
                lps[i][j] = max(lps[i + 1][j], lps[i][j - 1]);
            }
        }
    }
    int answer = 0;
    for (int k = 0; k + 1 < n; k++) {
        int current = (int)lps[0][k] * (int)lps[k + 1][n - 1];
        if (current > answer) {
            answer = current;
        }
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    int result = playWithWords(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
