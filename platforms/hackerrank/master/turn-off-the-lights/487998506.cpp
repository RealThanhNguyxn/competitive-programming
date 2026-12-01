#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'turnOffTheLights' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY c
 */

long turnOffTheLights(int k, vector<int> c) {
    int n = (int)c.size();
    int L = 2 * k + 1;
    vector<long long> W(L, 0);
    for (int m = 0; m < n; m++) {
        W[m % L] += (long long)c[m];
    }
    int rho = (n - 1) % L;
    int tau = ((n - 1) / L) % 2;
    long long best = -1;
    for (int tryB = 0; tryB < 2; tryB++) {
        int bRho = 1;
        if (rho < k) {
            bRho = tryB;
        } else if (tryB == 1) {
            continue;
        }
        vector<int> fixed(L, -1);
        for (int r = k; r < L; r++) {
            fixed[r] = 1;
        }
        fixed[rho] = bRho;
        bool ok = true;
        for (int t = n - 2 * k - 1; t <= n - k - 2; t++) {
            if (t < 0) {
                if (bRho != (tau ^ 1)) {
                    ok = false;
                }
            } else {
                int rt = t % L;
                int st = (t / L) % 2;
                int need = bRho ^ tau ^ 1 ^ st;
                if (fixed[rt] == -1) {
                    fixed[rt] = need;
                } else if (fixed[rt] != need) {
                    ok = false;
                }
            }
        }
        if (!ok) {
            continue;
        }
        const long long INF = (long long)4e18;
        long long dp0 = INF;
        long long dp1 = INF;
        if (fixed[0] != 1) {
            dp0 = 0;
        }
        if (fixed[0] != 0) {
            dp1 = W[0];
        }
        for (int r = 1; r < L; r++) {
            long long ndp0 = INF;
            long long ndp1 = INF;
            if (fixed[r] != 1) {
                ndp0 = min(dp0, dp1 + W[r]);
            }
            if (fixed[r] != 0) {
                ndp1 = min(dp1, dp0 + W[r]);
            }
            dp0 = ndp0;
            dp1 = ndp1;
        }
        long long cur = dp1;
        if (best == -1 || cur < best) {
            best = cur;
        }
    }
    return (long)best;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    string c_temp_temp;
    getline(cin, c_temp_temp);

    vector<string> c_temp = split(rtrim(c_temp_temp));

    vector<int> c(n);

    for (int i = 0; i < n; i++) {
        int c_item = stoi(c_temp[i]);

        c[i] = c_item;
    }

    long result = turnOffTheLights(k, c);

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
