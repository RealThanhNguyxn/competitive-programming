#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'isValid' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING s as parameter.
 */

string isValid(string s) {
    int freq[26] = {0};
    int length = s.size();
    for (int i = 0; i < length; i++) {
        freq[s[i] - 'a']++;
    }
    map<int, int> freqCount;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            freqCount[freq[i]]++;
        }
    }
    if (freqCount.size() == 1) {
        return "YES";
    }
    if (freqCount.size() > 2) {
        return "NO";
    }
    auto it = freqCount.begin();
    int f1 = it->first;
    int c1 = it->second;
    ++it;
    int f2 = it->first;
    int c2 = it->second;
    if (f1 == 1 && c1 == 1) {
        return "YES";
    }
    if (f2 == f1 + 1 && c2 == 1) {
        return "YES";
    }
    return "NO";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    string result = isValid(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
