#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'winningLotteryTicket' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts STRING_ARRAY tickets as parameter.
 */

long winningLotteryTicket(vector<string> tickets) {
    const int FULL = (1 << 10) - 1;
    vector<long long> count(1 << 10, 0);
    for (int i = 0; i < (int)tickets.size(); i++) {
        int mask = 0;
        for (int j = 0; j < (int)tickets[i].size(); j++) {
            mask |= 1 << (tickets[i][j] - '0');
        }
        count[mask]++;
    }
    long long answer = 0;
    for (int m1 = 0; m1 <= FULL; m1++) {
        if (count[m1] == 0) {
            continue;
        }
        for (int m2 = m1; m2 <= FULL; m2++) {
            if (count[m2] == 0) {
                continue;
            }
            if ((m1 | m2) == FULL) {
                if (m1 == m2) {
                    answer += count[m1] * (count[m1] - 1) / 2;
                } else {
                    answer += count[m1] * count[m2];
                }
            }
        }
    }
    return (long)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<string> tickets(n);

    for (int i = 0; i < n; i++) {
        string tickets_item;
        getline(cin, tickets_item);

        tickets[i] = tickets_item;
    }

    long result = winningLotteryTicket(tickets);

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
