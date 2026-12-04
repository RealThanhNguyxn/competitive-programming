#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'rationalSums' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER_ARRAY a
 *  3. INTEGER_ARRAY b
 */

int rationalSums(int n, vector<int> a, vector<int> b) {
    const long long MOD = 1000000007LL;
    auto modpow = [&](long long x, long long e) {
        long long r = 1;
        x %= MOD;
        while (e) {
            if (e & 1) r = r * x % MOD;
            x = x * x % MOD;
            e >>= 1;
        }
        return r;
    };

    int m = n;
    int amax = 0;
    for (int v : a) amax = max(amax, v);

    // Harmonic numbers H_t = sum_{s=1..t} 1/s (mod MOD).
    vector<long long> H(amax + 1, 0);
    for (int t = 1; t <= amax; t++) {
        H[t] = (H[t - 1] + modpow(t, MOD - 2)) % MOD;
    }

    // Partial fractions: P(x)/Q(x) = sum_i c_i / (x + a_i),
    // c_i = P(-a_i) / prod_{j != i} (a_j - a_i). The series sum equals
    // -sum_i c_i * H_{a_i} (since sum_i c_i = 0 as deg P <= m - 2).
    long long ans = 0;
    for (int i = 0; i < m; i++) {
        long long x = (MOD - a[i]) % MOD; // -a_i mod MOD
        long long p = 0;
        for (int t = (int)b.size() - 1; t >= 0; t--) {
            p = (p * x + (b[t] % MOD)) % MOD;
        }
        long long den = 1;
        for (int j = 0; j < m; j++) {
            if (j == i) continue;
            long long diff = (long long)a[j] - a[i];
            den = den * ((diff % MOD + MOD) % MOD) % MOD;
        }
        long long c = p * modpow(den, MOD - 2) % MOD;
        ans = (ans - c * H[a[i]] % MOD + MOD) % MOD;
    }
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    string b_temp_temp;
    getline(cin, b_temp_temp);

    vector<string> b_temp = split(rtrim(b_temp_temp));

    vector<int> b(n - 1);

    for (int i = 0; i < n - 1; i++) {
        int b_item = stoi(b_temp[i]);

        b[i] = b_item;
    }

    int result = rationalSums(n, a, b);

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
