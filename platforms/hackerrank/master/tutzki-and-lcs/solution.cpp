#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'tutzkiAndLcs' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING a
 *  2. STRING b
 */

int tutzkiAndLcs(string a, string b) {
    int n = (int)a.size();
    int m = (int)b.size();
    vector<vector<unsigned short>> dp1(n + 1, vector<unsigned short>(m + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp1[i][j] = dp1[i - 1][j - 1] + 1;
            } else {
                dp1[i][j] = max(dp1[i - 1][j], dp1[i][j - 1]);
            }
        }
    }
    int L = dp1[n][m];
    vector<int> dp2cur(m + 1, 0);
    vector<int> dp2next(m + 1, 0);
    int answer = 0;
    for (int p = n; p >= 0; p--) {
        bool seen[128] = {false};
        for (int q = 0; q < m; q++) {
            if ((int)dp1[p][q] + dp2cur[q + 1] == L) {
                seen[(unsigned char)b[q]] = true;
            }
        }
        for (int c = 0; c < 128; c++) {
            if (seen[c]) {
                answer++;
            }
        }
        if (p == 0) {
            break;
        }
        dp2next[m] = 0;
        for (int j = m - 1; j >= 0; j--) {
            if (a[p - 1] == b[j]) {
                dp2next[j] = 1 + dp2cur[j + 1];
            } else {
                dp2next[j] = max(dp2cur[j], dp2next[j + 1]);
            }
        }
        dp2cur = dp2next;
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string a;
    getline(cin, a);

    string b;
    getline(cin, b);

    int result = tutzkiAndLcs(a, b);

    fout << result << "\n";

    fout.close();

    return 0;
}
