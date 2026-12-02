#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'uniqueDivideAndConquer' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 */

int uniqueDivideAndConquer(int n, int m) {
    long long mod = m;
    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        fact[i] = fact[i - 1] * i % mod;
    }
    vector<long long> invFact(n + 1, 1);
    {
        long long base = fact[n];
        long long exp = mod - 2;
        long long res = 1;
        while (exp > 0) {
            if (exp & 1LL) {
                res = res * base % mod;
            }
            base = base * base % mod;
            exp >>= 1;
        }
        invFact[n] = res;
    }
    for (int i = n; i >= 1; i--) {
        invFact[i - 1] = invFact[i] * i % mod;
    }
    auto C = [&fact, &invFact, mod](int N, int K) -> long long {
        if (K < 0 || K > N) {
            return 0;
        }
        return fact[N] * invFact[K] % mod * invFact[N - K] % mod;
    };
    vector<long long> f(n + 1, 0);
    vector<long long> F(n + 1, 0);
    F[0] = 1;
    for (int N = 0; N < n; N++) {
        long long h = F[N];
        for (int s = N / 2 + 1; s <= N; s++) {
            long long term = C(N, s) * s % mod * f[s] % mod * F[N - s] % mod;
            h = (h - term + mod) % mod;
        }
        f[N + 1] = (N + 1) % mod * h % mod;
        long long sum = 0;
        for (int s = 1; s <= N + 1; s++) {
            long long term = C(N, s - 1) * s % mod * f[s] % mod * F[N + 1 - s] % mod;
            sum = (sum + term) % mod;
        }
        F[N + 1] = sum;
    }
    return (int)(f[n] % mod);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int result = uniqueDivideAndConquer(n, m);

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
