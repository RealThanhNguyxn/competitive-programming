#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'luckyNumbers' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. LONG_INTEGER a
 *  2. LONG_INTEGER b
 */

long luckyNumbers(long a, long b) {
    const int MAXS = 171;
    const int MAXQ = 1539;
    const int MAXD = 19;
    static vector<long long> table;
    static vector<int> isPrime;
    static bool ready = false;
    auto idx = [&](int rem, int sum, int sq) {
        return ((rem * (MAXS + 1) + sum) * (MAXQ + 1) + sq);
    };
    if (!ready) {
        ready = true;
        isPrime.assign(MAXQ + 1, 1);
        isPrime[0] = 0;
        if (MAXQ >= 1) {
            isPrime[1] = 0;
        }
        for (int p = 2; p * p <= MAXQ; p++) {
            if (isPrime[p]) {
                for (int m = p * p; m <= MAXQ; m += p) {
                    isPrime[m] = 0;
                }
            }
        }
        table.assign((MAXD + 1) * (MAXS + 1) * (MAXQ + 1), 0);
        for (int sum = 0; sum <= MAXS; sum++) {
            for (int sq = 0; sq <= MAXQ; sq++) {
                if (isPrime[sum] && isPrime[sq]) {
                    table[idx(0, sum, sq)] = 1;
                }
            }
        }
        for (int rem = 1; rem <= MAXD; rem++) {
            for (int sum = 0; sum <= MAXS; sum++) {
                for (int sq = 0; sq <= MAXQ; sq++) {
                    long long total = 0;
                    for (int d = 0; d <= 9; d++) {
                        int ns = sum + d;
                        int nq = sq + d * d;
                        if (ns <= MAXS && nq <= MAXQ) {
                            total += table[idx(rem - 1, ns, nq)];
                        }
                    }
                    table[idx(rem, sum, sq)] = total;
                }
            }
        }
    }
    auto countLE = [&](long long x) -> long long {
        if (x < 0) {
            return 0;
        }
        string str = to_string(x);
        int len = (int)str.size();
        long long res = 0;
        int sum = 0;
        int sq = 0;
        for (int i = 0; i < len; i++) {
            int d = str[i] - '0';
            int rem = len - i - 1;
            for (int nd = 0; nd < d; nd++) {
                res += table[idx(rem, sum + nd, sq + nd * nd)];
            }
            sum += d;
            sq += d * d;
        }
        if (isPrime[sum] && isPrime[sq]) {
            res += 1;
        }
        return res;
    };
    long long ans = countLE(b) - countLE(a - 1);
    return (long)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        long a = stol(first_multiple_input[0]);

        long b = stol(first_multiple_input[1]);

        long result = luckyNumbers(a, b);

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

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
