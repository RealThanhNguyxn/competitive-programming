#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'polynomialDivision' function below.
 *
 * The function is expected to return a STRING_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER a
 *  2. INTEGER b
 *  3. 2D_INTEGER_ARRAY queries
 */

vector<string> polynomialDivision(int a, int b, vector<int> c, vector<vector<int>> queries) {
    const long long MOD = 1000000007LL;
    int n = c.size();
    vector<string> ans;
    vector<long long> cur(n);
    for (int i = 0; i < n; i++) {
        cur[i] = c[i] % MOD;
    }
    if (b % MOD == 0) {
        for (int qi = 0; qi < (int)queries.size(); qi++) {
            int type = queries[qi][0];
            if (type == 1) {
                cur[queries[qi][1]] = queries[qi][2] % MOD;
            } else {
                if (cur[queries[qi][1]] == 0) {
                    ans.push_back("Yes");
                } else {
                    ans.push_back("No");
                }
            }
        }
        return ans;
    }
    function<long long(long long, long long)> modPow = [&](long long base, long long exp) {
        long long res = 1;
        base = base % MOD;
        while (exp > 0) {
            if (exp % 2 == 1) {
                res = res * base % MOD;
            }
            base = base * base % MOD;
            exp = exp / 2;
        }
        return res;
    };
    long long invA = modPow(a % MOD, MOD - 2);
    long long root = (MOD - (b % MOD) * invA % MOD) % MOD;
    vector<long long> powR(n);
    if (n > 0) {
        powR[0] = 1;
        for (int i = 1; i < n; i++) {
            powR[i] = powR[i - 1] * root % MOD;
        }
    }
    vector<long long> bit(n + 2, 0);
    function<void(int, long long)> bitAdd = [&](int idx, long long val) {
        idx = idx + 1;
        val = (val % MOD + MOD) % MOD;
        while (idx < (int)bit.size()) {
            bit[idx] = (bit[idx] + val) % MOD;
            idx += idx & (-idx);
        }
    };
    function<long long(int)> bitSum = [&](int idx) {
        idx = idx + 1;
        long long sum = 0;
        while (idx > 0) {
            sum = (sum + bit[idx]) % MOD;
            idx -= idx & (-idx);
        }
        return sum;
    };
    for (int i = 0; i < n; i++) {
        bitAdd(i, cur[i] * powR[i] % MOD);
    }
    for (int qi = 0; qi < (int)queries.size(); qi++) {
        int type = queries[qi][0];
        if (type == 1) {
            int idx = queries[qi][1];
            long long x = queries[qi][2] % MOD;
            long long delta = (x - cur[idx] + MOD) % MOD;
            bitAdd(idx, delta * powR[idx] % MOD);
            cur[idx] = x;
        } else {
            int l = queries[qi][1];
            int r = queries[qi][2];
            long long sum = (bitSum(r) - bitSum(l - 1) + MOD) % MOD;
            if (sum == 0) {
                ans.push_back("Yes");
            } else {
                ans.push_back("No");
            }
        }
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

    int a = stoi(first_multiple_input[1]);

    int b = stoi(first_multiple_input[2]);

    int q = stoi(first_multiple_input[3]);

    string c_temp_temp;
    getline(cin, c_temp_temp);

    vector<string> c_temp = split(rtrim(c_temp_temp));

    vector<int> c(n);

    for (int i = 0; i < n; i++) {
        int c_item = stoi(c_temp[i]);

        c[i] = c_item;
    }

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(3);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }
    vector<string> result = polynomialDivision(a, b, c, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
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
