#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'king' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY army
 *  2. INTEGER k
 */

int king(vector<int> army, int k) {
    const long long MOD = 1000000007LL;
    const long long INV4 = 250000002LL;
    auto modpow = [&](long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1LL) {
                res = res * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1LL;
        }
        return res;
    };
    auto powComplex = [&](long long exp) {
        long long rx = 1;
        long long ry = 0;
        long long bx = 1;
        long long by = 1;
        while (exp > 0) {
            if (exp & 1LL) {
                long long nx = (rx * bx - ry * by) % MOD;
                long long ny = (rx * by + ry * bx) % MOD;
                rx = (nx + MOD) % MOD;
                ry = (ny + MOD) % MOD;
            }
            long long nx = (bx * bx - by * by) % MOD;
            long long ny = (2 * bx * by) % MOD;
            bx = (nx + MOD) % MOD;
            by = (ny + MOD) % MOD;
            exp >>= 1LL;
        }
        return rx;
    };
    vector<long long> dp(k + 1, 0);
    dp[0] = 1;
    for (size_t idx = 0; idx < army.size(); idx++) {
        long long A = army[idx];
        long long pow2 = modpow(2, A);
        long long x = powComplex(A);
        long long f = (pow2 + 2 * x) % MOD;
        f = f * INV4 % MOD;
        int up = (int)min<size_t>(idx + 1, (size_t)k);
        for (int t = up; t >= 1; t--) {
            dp[t] = (dp[t] + dp[t - 1] * f) % MOD;
        }
    }
    return (int)dp[k];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    string army_temp_temp;
    getline(cin, army_temp_temp);

    vector<string> army_temp = split(rtrim(army_temp_temp));

    vector<int> army(n);

    for (int i = 0; i < n; i++) {
        int army_item = stoi(army_temp[i]);

        army[i] = army_item;
    }

    int result = king(army, k);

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
