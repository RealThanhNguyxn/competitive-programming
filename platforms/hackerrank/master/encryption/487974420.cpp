#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'encryption' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts STRING s as parameter.
 */

string encryption(string s) {
    string text = "";
    int length = s.size();
    for (int i = 0; i < length; i++) {
        if (s[i] != ' ') {
            text += s[i];
        }
    }
    int L = text.size();
    int rows = (int) sqrt(L);
    int cols = (int) ceil(sqrt(L));
    if (rows * cols < L) {
        rows++;
    }
    string result = "";
    for (int c = 0; c < cols; c++) {
        if (c > 0) {
            result += ' ';
        }
        for (int r = 0; r < rows; r++) {
            int index = r * cols + c;
            if (index < L) {
                result += text[index];
            }
        }
    }
    return result;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s;
    getline(cin, s);

    string result = encryption(s);

    fout << result << "\n";

    fout.close();

    return 0;
}
