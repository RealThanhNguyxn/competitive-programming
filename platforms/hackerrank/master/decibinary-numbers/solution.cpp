#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'decibinaryNumbers' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts LONG_INTEGER x as parameter.
 */

long decibinaryNumbers(long x) {
    static const int MAXV = 300000;
    static const int P = 19;
    static const long long INF = (long long)4e18;
    static vector<vector<long long>> dp;
    static vector<long long> pref;
    static bool init = false;
    if (!init) {
        init = true;
        dp.assign(P, vector<long long>(MAXV + 1, 0));
        for (int j = 0; j <= 9 && j <= MAXV; j++) {
            dp[0][j] = 1;
        }
        for (int i = 1; i < P; i++) {
            long long pw = 1LL << i;
            for (int j = 0; j <= MAXV; j++) {
                long long sum = 0;
                for (int d = 0; d <= 9 && d * pw <= j; d++) {
                    sum += dp[i - 1][j - d * pw];
                    if (sum >= INF) {
                        sum = INF;
                        break;
                    }
                }
                dp[i][j] = sum;
            }
        }
        pref.assign(MAXV + 1, 0);
        long long run = 0;
        for (int j = 0; j <= MAXV; j++) {
            run += dp[P - 1][j];
            if (run >= INF) {
                run = INF;
            }
            pref[j] = run;
        }
    }
    int lo = 0;
    int hi = MAXV;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (pref[mid] >= x) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    int v = lo;
    long long k = x - (v > 0 ? pref[v - 1] : 0);
    if (v == 0) {
        return 0;
    }
    int len = 1;
    while (true) {
        long long cntL = 0;
        long long pw = 1LL << (len - 1);
        for (int d = 1; d <= 9 && d * pw <= v; d++) {
            long long rem = v - d * pw;
            if (len == 1) {
                cntL += (rem == 0 ? 1 : 0);
            } else {
                cntL += dp[len - 2][rem];
            }
            if (cntL >= INF) {
                cntL = INF;
                break;
            }
        }
        if (k > cntL) {
            k -= cntL;
            len++;
        } else {
            break;
        }
    }
    long long ans = 0;
    long long rem = v;
    for (int pos = len - 1; pos >= 0; pos--) {
        long long pw = 1LL << pos;
        int start = (pos == len - 1 ? 1 : 0);
        for (int d = start; d <= 9; d++) {
            if (d * pw > rem) {
                break;
            }
            long long cnt;
            if (pos == 0) {
                cnt = (rem - d == 0 ? 1 : 0);
            } else {
                cnt = dp[pos - 1][rem - d * pw];
            }
            if (k > cnt) {
                k -= cnt;
            } else {
                ans = ans * 10 + d;
                rem -= d * pw;
                break;
            }
        }
    }
    return (long)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string x_temp;
        getline(cin, x_temp);

        long x = stol(ltrim(rtrim(x_temp)));

        long result = decibinaryNumbers(x);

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
