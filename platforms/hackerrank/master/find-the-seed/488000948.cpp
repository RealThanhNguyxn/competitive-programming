#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'findSeed' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY f
 *  3. INTEGER_ARRAY c
 */

vector<int> findSeed(int k, vector<int> f, vector<int> c) {
    const long long MOD = 1000000007LL;
    int n = (int)f.size();
    long long base = c[n - 1] % MOD;
    long long invCN = 1;
    long long cur = base;
    long long exp = MOD - 2;
    while (exp > 0) {
        if (exp & 1LL) {
            invCN = invCN * cur % MOD;
        }
        cur = cur * cur % MOD;
        exp >>= 1;
    }
    vector<vector<long long>> mat(n, vector<long long>(n, 0));
    for (int i = 0; i < n - 1; i++) {
        long long coeff = (c[n - 2 - i] % MOD) * invCN % MOD;
        mat[0][i] = (MOD - coeff) % MOD;
    }
    mat[0][n - 1] = invCN;
    for (int i = 1; i < n; i++) {
        mat[i][i - 1] = 1;
    }
    vector<vector<long long>> res(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) {
        res[i][i] = 1;
    }
    auto multiply = [](const vector<vector<long long>> &A, const vector<vector<long long>> &B, int sz, long long mod) -> vector<vector<long long>> {
        vector<vector<long long>> C(sz, vector<long long>(sz, 0));
        for (int i = 0; i < sz; i++) {
            for (int kk = 0; kk < sz; kk++) {
                if (A[i][kk] == 0) {
                    continue;
                }
                long long aik = A[i][kk];
                for (int j = 0; j < sz; j++) {
                    C[i][j] = (C[i][j] + aik * B[kk][j]) % mod;
                }
            }
        }
        return C;
    };
    long long steps = (long long)k - n + 1;
    while (steps > 0) {
        if (steps & 1LL) {
            res = multiply(res, mat, n, MOD);
        }
        mat = multiply(mat, mat, n, MOD);
        steps >>= 1;
    }
    vector<long long> state(n);
    for (int i = 0; i < n; i++) {
        state[i] = f[n - 1 - i] % MOD;
    }
    vector<int> ans(n);
    for (int i = 0; i < n; i++) {
        long long acc = 0;
        for (int j = 0; j < n; j++) {
            acc = (acc + res[n - 1 - i][j] * state[j]) % MOD;
        }
        ans[i] = (int)acc;
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    string f_temp_temp;
    getline(cin, f_temp_temp);

    vector<string> f_temp = split(rtrim(f_temp_temp));

    vector<int> f(n);

    for (int i = 0; i < n; i++) {
        int f_item = stoi(f_temp[i]);

        f[i] = f_item;
    }

    string c_temp_temp;
    getline(cin, c_temp_temp);

    vector<string> c_temp = split(rtrim(c_temp_temp));

    vector<int> c(n);

    for (int i = 0; i < n; i++) {
        int c_item = stoi(c_temp[i]);

        c[i] = c_item;
    }

    vector<int> result = findSeed(k, f, c);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << " ";
        }
    }

    fout << "\n";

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
