#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'reverseShuffleMerge' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING s as parameter.
 */

string reverseShuffleMerge(string s) {
    int n = (int)s.size();
    vector<int> total(26, 0);
    for (int i = 0; i < n; i++) {
        total[s[i] - 'a']++;
    }
    vector<int> need(26, 0);
    vector<int> rem(26, 0);
    for (int c = 0; c < 26; c++) {
        need[c] = total[c] / 2;
        rem[c] = total[c];
    }
    string stack;
    for (int i = n - 1; i >= 0; i--) {
        char ch = s[i];
        int c = ch - 'a';
        rem[c]--;
        if (need[c] == 0) {
            continue;
        }
        while (!stack.empty()) {
            char top = stack.back();
            int tc = top - 'a';
            if (top > ch && rem[tc] >= need[tc] + 1) {
                stack.pop_back();
                need[tc]++;
            } else {
                break;
            }
        }
        stack.push_back(ch);
        need[c]--;
    }
    return stack;

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    string result = reverseShuffleMerge(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
