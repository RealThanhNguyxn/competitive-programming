#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'timeInWords' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER h
 *  2. INTEGER m
 */

string timeInWords(int h, int m) {
    string hourWords[13] = {"", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten", "eleven", "twelve"};
    string ones[20] = {"zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten", "eleven", "twelve", "thirteen", "fourteen", "fifteen", "sixteen", "seventeen", "eighteen", "nineteen"};
    if (m == 0) {
        return hourWords[h] + " o' clock";
    }
    int minuteValue = m;
    if (m > 30) {
        minuteValue = 60 - m;
    }
    string minuteWord = "";
    if (minuteValue == 15) {
        minuteWord = "quarter";
    } else if (minuteValue == 30) {
        minuteWord = "half";
    } else if (minuteValue < 20) {
        minuteWord = ones[minuteValue];
    } else {
        minuteWord = "twenty";
        if (minuteValue % 10 != 0) {
            minuteWord += " " + ones[minuteValue % 10];
        }
    }
    string phrase = minuteWord;
    if (minuteValue != 15 && minuteValue != 30) {
        if (minuteValue == 1) {
            phrase += " minute";
        } else {
            phrase += " minutes";
        }
    }
    if (m <= 30) {
        return phrase + " past " + hourWords[h];
    }
    int nextHour = h % 12 + 1;
    return phrase + " to " + hourWords[nextHour];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string h_temp;
    getline(cin, h_temp);

    int h = stoi(ltrim(rtrim(h_temp)));

    string m_temp;
    getline(cin, m_temp);

    int m = stoi(ltrim(rtrim(m_temp)));

    string result = timeInWords(h, m);

    fout << result << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}
