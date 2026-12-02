#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'tastesLikeWinning' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 */

int tastesLikeWinning(int n, int m) {
    const long long MOD = 1000000007LL;
    if (m < 31 && n > ((1LL << m) - 1)) {
        return 0;
    }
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
    int half = n / 2;
    long long factN = 1;
    long long factHalf = 1;
    for (int i = 1; i <= n; i++) {
        factN = factN * i % MOD;
        if (i == half) {
            factHalf = factN;
        }
    }
    if (half == 0) {
        factHalf = 1;
    }
    long long pow2m = modpow(2, m);
    long long Kmod = (pow2m - 1 + MOD) % MOD;
    long long pow2m1 = modpow(2, m - 1);
    long long K2mod = (pow2m1 - 1 + MOD) % MOD;
    long long prodK = 1;
    for (int i = 0; i < n; i++) {
        long long term = Kmod - i;
        term %= MOD;
        if (term < 0) {
            term += MOD;
        }
        prodK = prodK * term % MOD;
        if (prodK == 0) {
            break;
        }
    }
    long long A = prodK * modpow(factN, MOD - 2) % MOD;
    long long prodK2 = 1;
    for (int i = 0; i < half; i++) {
        long long term = K2mod - i;
        term %= MOD;
        if (term < 0) {
            term += MOD;
        }
        prodK2 = prodK2 * term % MOD;
        if (prodK2 == 0) {
            break;
        }
    }
    long long C2 = prodK2 * modpow(factHalf, MOD - 2) % MOD;
    int signExp = (n + 1) / 2;
    long long B = (signExp % 2 == 1) ? (MOD - C2) % MOD : C2;
    long long AminusB = (A - B + MOD) % MOD;
    long long ans = factN * Kmod % MOD;
    ans = ans * AminusB % MOD;
    ans = ans * modpow(pow2m, MOD - 2) % MOD;
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int result = tastesLikeWinning(n, m);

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
