#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'makingAnagrams' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING s1
 *  2. STRING s2
 */

int makingAnagrams(string s1, string s2) {
    vector<int> freq(26, 0);
    int n1 = s1.size();
    for (int i = 0; i < n1; i++) {
        freq[s1[i] - 'a']++;
    }
    int n2 = s2.size();
    for (int i = 0; i < n2; i++) {
        freq[s2[i] - 'a']--;
    }
    int deletions = 0;
    for (int c = 0; c < 26; c++) {
        deletions += abs(freq[c]);
    }
    return deletions;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s1;
    getline(cin, s1);

    string s2;
    getline(cin, s2);

    int result = makingAnagrams(s1, s2);

    fout << result << "\n";

    fout.close();

    return 0;
}
