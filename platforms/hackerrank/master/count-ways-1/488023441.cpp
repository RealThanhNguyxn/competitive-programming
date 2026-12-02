#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'countWays' function below.
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY arr
 *  2. LONG_INTEGER l
 *  3. LONG_INTEGER r
 */

int countWays(vector<int> arr, long l, long r) {
    const long long MOD = 1000000007LL;
    int N = (int)arr.size();
    auto gcdll = [&](long long a, long long b) {
        while (b != 0) {
            long long t = a % b;
            a = b;
            b = t;
        }
        return a;
    };
    long long M = 1;
    for (int i = 0; i < N; i++) {
        long long g = gcdll(M, arr[i]);
        M = M / g * arr[i];
    }
    int deg = N;
    long long Xmax = M * (deg + 2);
    vector<int> F((size_t)Xmax + 1, 0);
    F[0] = 1;
    for (int i = 0; i < N; i++) {
        int a = arr[i];
        for (long long x = a; x <= Xmax; x++) {
            F[(size_t)x] += F[(size_t)(x - a)];
            if (F[(size_t)x] >= MOD) {
                F[(size_t)x] -= (int)MOD;
            }
        }
    }
    vector<int> pref((size_t)Xmax + 1, 0);
    long long running = 0;
    for (long long x = 0; x <= Xmax; x++) {
        running += F[(size_t)x];
        if (running >= MOD) {
            running -= MOD;
        }
        pref[(size_t)x] = (int)running;
    }
    auto modpow = [&](long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        if (base < 0) {
            base += MOD;
        }
        while (exp > 0) {
            if (exp & 1LL) {
                res = res * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1LL;
        }
        return res;
    };
    auto prefixSum = [&](long long T) -> long long {
        if (T < 0) {
            return 0;
        }
        if (T <= Xmax) {
            return pref[(size_t)T];
        }
        long long rem = T % M;
        long long t = (T - rem) / M;
        vector<long long> y(deg + 1, 0);
        for (int i = 0; i <= deg; i++) {
            y[i] = pref[(size_t)(rem + M * i)];
        }
        long long x = t % MOD;
        long long ans = 0;
        for (int i = 0; i <= deg; i++) {
            long long num = 1;
            long long den = 1;
            for (int j = 0; j <= deg; j++) {
                if (j == i) {
                    continue;
                }
                num = num * ((x - j + MOD) % MOD) % MOD;
                den = den * ((i - j + MOD) % MOD) % MOD;
            }
            long long term = y[i] * num % MOD;
            term = term * modpow(den, MOD - 2) % MOD;
            ans += term;
            if (ans >= MOD) {
                ans -= MOD;
            }
        }
        return ans;
    };
    long long ans = prefixSum(r) - prefixSum(l - 1);
    ans %= MOD;
    if (ans < 0) {
        ans += MOD;
    }
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string arr_count_temp;
    getline(cin, arr_count_temp);    int arr_count = stoi(ltrim(rtrim(arr_count_temp)));

    string arr_temp_temp;
    getline(cin, arr_temp_temp);

    vector<string> arr_temp = split(rtrim(arr_temp_temp));

    vector<int> arr(arr_count);

    for (int i = 0; i < arr_count; i++) {
        int arr_item = stoi(arr_temp[i]);

        arr[i] = arr_item;
    }

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    long l = stol(first_multiple_input[0]);

    long r = stol(first_multiple_input[1]);

    int result = countWays(arr, l, r);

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
