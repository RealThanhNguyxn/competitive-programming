#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'beautifulStrings' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts STRING s as parameter.
 */

long beautifulStrings(string s) {
    int n = (int)s.size();
    vector<int> inA(n, 0);
    for (int i = 0; i + 1 < n; i++) {
        if (s[i] != s[i + 1]) {
            inA[i] = 1;
        }
    }
    vector<long long> suffixA(n + 2, 0);
    for (int i = n - 1; i >= 0; i--) {
        suffixA[i] = suffixA[i + 1] + inA[i];
    }
    long long ans = 0;
    for (int a = 0; a + 1 < n; a++) {
        if (!inA[a]) {
            continue;
        }
        long long cnt = 0;
        if (a + 2 <= n - 1) {
            cnt += 1;
        }
        if (a + 2 <= n - 2) {
            cnt += suffixA[a + 2] - suffixA[n - 1];
        }
        ans += cnt;
    }
    for (int a = 0; a + 1 < n; a++) {
        if (a + 2 == n) {
            ans += 1;
        } else if (s[a] != s[a + 2] && s[a + 1] != s[a + 2]) {
            ans += 1;
        }
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    long result = beautifulStrings(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
