#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

const int ANSWER_MOD = 100003;
const int NTT_MOD_1 = 998244353;
const int NTT_MOD_2 = 1004535809;
const int NTT_G = 3;

long long mod_pow(long long base, long long exponent, long long mod) {
    long long result = 1;
    while (exponent > 0) {
        if (exponent & 1LL) {
            result = result * base % mod;
        }
        base = base * base % mod;
        exponent >>= 1LL;
    }
    return result;
}

void ntt(vector<int> &a, bool invert, int mod) {
    int n = static_cast<int>(a.size());
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;
        if (i < j) {
            swap(a[i], a[j]);
        }
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = static_cast<int>(mod_pow(NTT_G, (mod - 1) / len, mod));
        if (invert) {
            wlen = static_cast<int>(mod_pow(wlen, mod - 2, mod));
        }
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < len / 2; ++j) {
                int u = a[i + j];
                int v = static_cast<int>(a[i + j + len / 2] * w % mod);
                a[i + j] = u + v < mod ? u + v : u + v - mod;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + mod;
                w = w * wlen % mod;
            }
        }
    }
    if (invert) {
        long long n_inv = mod_pow(n, mod - 2, mod);
        for (int &x : a) {
            x = static_cast<int>(x * n_inv % mod);
        }
    }
}

vector<int> multiply_mod(const vector<int> &a, const vector<int> &b, int mod) {
    int need = static_cast<int>(a.size() + b.size() - 1);
    int n = 1;
    while (n < need) {
        n <<= 1;
    }
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n);
    fb.resize(n);
    ntt(fa, false, mod);
    ntt(fb, false, mod);
    for (int i = 0; i < n; ++i) {
        fa[i] = static_cast<int>(static_cast<long long>(fa[i]) * fb[i] % mod);
    }
    ntt(fa, true, mod);
    fa.resize(need);
    return fa;
}

// Multiply polynomials with coefficients modulo ANSWER_MOD. Large
// products go through two NTT primes and CRT (exact values stay
// below 3e14, well inside the CRT range).
vector<int> multiply(const vector<int> &a, const vector<int> &b) {
    int need = static_cast<int>(a.size() + b.size() - 1);
    vector<int> result(need, 0);
    if (static_cast<long long>(a.size()) * static_cast<long long>(b.size()) <= 5000) {
        for (size_t i = 0; i < a.size(); ++i) {
            for (size_t j = 0; j < b.size(); ++j) {
                result[i + j] = (result[i + j] + static_cast<long long>(a[i]) * b[j]) % ANSWER_MOD;
            }
        }
        return result;
    }
    vector<int> r1 = multiply_mod(a, b, NTT_MOD_1);
    vector<int> r2 = multiply_mod(a, b, NTT_MOD_2);
    static const long long inv_p1 = mod_pow(NTT_MOD_1, NTT_MOD_2 - 2, NTT_MOD_2);
    for (int i = 0; i < need; ++i) {
        long long t = (static_cast<long long>(r2[i]) - r1[i]) % NTT_MOD_2;
        if (t < 0) {
            t += NTT_MOD_2;
        }
        t = t * inv_p1 % NTT_MOD_2;
        __int128 value = static_cast<__int128>(r1[i]) + static_cast<__int128>(NTT_MOD_1) * t;
        result[i] = static_cast<int>(value % ANSWER_MOD);
    }
    return result;
}

struct SmallestFirst {
    bool operator()(const vector<int> &a, const vector<int> &b) const {
        return a.size() > b.size();
    }
};

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY A
 *  2. INTEGER_ARRAY queries
 */

vector<int> solve(vector<int> A, vector<int> queries) {
    int n = static_cast<int>(A.size());
    vector<int> answers;
    if (n == 0) {
        return vector<int>(queries.size(), 0);
    }
    // The coefficient of x^K in prod_i (1 + A[i] x) is the sum of
    // products over all K-element sublists. Build it by divide
    // and conquer, always merging the smallest polynomials.
    priority_queue<vector<int>, vector<vector<int>>, SmallestFirst> pq;
    for (int value : A) {
        pq.push(vector<int>{1, value % ANSWER_MOD});
    }
    while (pq.size() > 1) {
        vector<int> left = pq.top();
        pq.pop();
        vector<int> right = pq.top();
        pq.pop();
        pq.push(multiply(left, right));
    }
    vector<int> poly = pq.top();
    for (int k : queries) {
        answers.push_back(k <= n ? poly[k] : 0);
    }
    return answers;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string A_count_temp;
    getline(cin, A_count_temp);

    int A_count = stoi(ltrim(rtrim(A_count_temp)));

    string A_temp_temp;
    getline(cin, A_temp_temp);

    vector<string> A_temp = split(rtrim(A_temp_temp));

    vector<int> A(A_count);

    for (int i = 0; i < A_count; i++) {
        int A_item = stoi(A_temp[i]);

        A[i] = A_item;
    }

    string queries_count_temp;
    getline(cin, queries_count_temp);

    int queries_count = stoi(ltrim(rtrim(queries_count_temp)));

    vector<int> queries(queries_count);

    for (int i = 0; i < queries_count; i++) {
        string queries_item_temp;
        getline(cin, queries_item_temp);

        int queries_item = stoi(ltrim(rtrim(queries_item_temp)));

        queries[i] = queries_item;
    }

    vector<int> result = solve(A, queries);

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
