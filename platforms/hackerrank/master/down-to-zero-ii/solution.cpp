#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'downToZero' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER n as parameter.
 */

int downToZero(int n) {
    static vector<int> dp;
    static bool computed = false;
    if (!computed) {
        int maxN = 1000000;
        dp.assign(maxN + 1, 1000000000);
        dp[0] = 0;
        for (int x = 0; x <= maxN; ++x) {
            if (x + 1 <= maxN && dp[x + 1] > dp[x] + 1) {
                dp[x + 1] = dp[x] + 1;
            }
            for (int i = 2; i <= x && (long long)x * i <= maxN; ++i) {
                int nxt = x * i;
                if (dp[nxt] > dp[x] + 1) {
                    dp[nxt] = dp[x] + 1;
                }
            }
        }
        computed = true;
    }
    return dp[n];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        int result = downToZero(n);

        fout << result << "\n";
    }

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
