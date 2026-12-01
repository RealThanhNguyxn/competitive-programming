#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'shortPalindrome' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING s as parameter.
 */

int shortPalindrome(string s) {
    const long long MOD = 1000000007LL;
    long long single[26] = {0};
    long long pairCount[26][26] = {0};
    long long triple[26][26] = {0};
    long long answer = 0;
    int n = s.size();
    for (int i = 0; i < n; i++) {
        int ch = s[i] - 'a';
        for (int y = 0; y < 26; y++) {
            answer = (answer + triple[ch][y]) % MOD;
        }
        for (int x = 0; x < 26; x++) {
            triple[x][ch] = (triple[x][ch] + pairCount[x][ch]) % MOD;
        }
        for (int x = 0; x < 26; x++) {
            pairCount[x][ch] = (pairCount[x][ch] + single[x]) % MOD;
        }
        single[ch]++;
    }
    return (int) answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    int result = shortPalindrome(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
