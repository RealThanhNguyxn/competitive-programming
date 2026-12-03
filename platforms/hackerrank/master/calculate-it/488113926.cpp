#include <bits/stdc++.h>

using namespace std;

struct BigInt {
    int sign; // -1, 0, 1
    vector<uint32_t> d; // base 1e9, little endian, no trailing zeros
    static const uint32_t BASE = 1000000000;
    BigInt() : sign(0) {}
    BigInt(long long v) {
        if (v == 0) { sign = 0; return; }
        sign = v < 0 ? -1 : 1;
        unsigned long long u = v < 0 ? -(unsigned long long)v : (unsigned long long)v;
        while (u) { d.push_back(uint32_t(u % BASE)); u /= BASE; }
    }
    void norm() {
        while (!d.empty() && d.back() == 0) d.pop_back();
        if (d.empty()) sign = 0;
    }
    static int cmpAbs(const BigInt& a, const BigInt& b) {
        if (a.d.size() != b.d.size()) return a.d.size() < b.d.size() ? -1 : 1;
        for (int i = (int)a.d.size() - 1; i >= 0; i--)
            if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1;
        return 0;
    }
    static BigInt addAbs(const BigInt& a, const BigInt& b, int s) {
        BigInt r;
        r.sign = s;
        size_t n = max(a.d.size(), b.d.size());
        r.d.assign(n + 1, 0);
        unsigned long long carry = 0;
        for (size_t i = 0; i < n; i++) {
            unsigned long long cur = carry + (i < a.d.size() ? a.d[i] : 0) + (i < b.d.size() ? b.d[i] : 0);
            r.d[i] = uint32_t(cur % BASE);
            carry = cur / BASE;
        }
        r.d[n] = uint32_t(carry);
        r.norm();
        return r;
    }
    static BigInt subAbs(const BigInt& a, const BigInt& b, int s) { // |a|>=|b|
        BigInt r;
        r.sign = s;
        r.d.assign(a.d.size(), 0);
        long long borrow = 0;
        for (size_t i = 0; i < a.d.size(); i++) {
            long long cur = (long long)a.d[i] - borrow - (i < b.d.size() ? (long long)b.d[i] : 0);
            if (cur < 0) { cur += BASE; borrow = 1; } else borrow = 0;
            r.d[i] = uint32_t(cur);
        }
        r.norm();
        return r;
    }
    BigInt operator+(const BigInt& o) const {
        if (sign == 0) return o;
        if (o.sign == 0) return *this;
        if (sign == o.sign) return addAbs(*this, o, sign);
        int c = cmpAbs(*this, o);
        if (c == 0) return BigInt();
        if (c > 0) return subAbs(*this, o, sign);
        return subAbs(o, *this, o.sign);
    }
    BigInt operator-(const BigInt& o) const {
        BigInt t = o;
        t.sign = -t.sign;
        return *this + t;
    }
    BigInt operator*(const BigInt& o) const {
        if (sign == 0 || o.sign == 0) return BigInt();
        BigInt r;
        r.sign = sign * o.sign;
        r.d.assign(d.size() + o.d.size(), 0);
        for (size_t i = 0; i < d.size(); i++) {
            unsigned long long carry = 0;
            for (size_t j = 0; j < o.d.size(); j++) {
                unsigned long long cur = r.d[i + j] + carry + (unsigned long long)d[i] * o.d[j];
                r.d[i + j] = uint32_t(cur % BASE);
                carry = cur / BASE;
            }
            r.d[i + o.d.size()] += uint32_t(carry);
        }
        r.norm();
        return r;
    }
    BigInt& operator+=(const BigInt& o) { *this = *this + o; return *this; }
    string to_string() const {
        if (sign == 0) return "0";
        string s = sign < 0 ? "-" : "";
        s += std::to_string(d.back());
        char buf[16];
        for (int i = (int)d.size() - 2; i >= 0; i--) {
            snprintf(buf, sizeof(buf), "%09u", d[i]);
            s += buf;
        }
        return s;
    }
};

using cpp_int = BigInt;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. STRING x
 */

string solve(int k, string x) {
    // Base-k digits of x (little endian), via repeated division of the decimal string.
    vector<int> digs;
    string cur = x;
    while (!(cur.size() == 1 && cur[0] == '0')) {
        string nxt;
        int rem = 0;
        for (char ch : cur) {
            int v = rem * 10 + (ch - '0');
            int q = v / k;
            rem = v % k;
            if (!nxt.empty() || q != 0) nxt.push_back(char('0' + q));
        }
        if (nxt.empty()) nxt = "0";
        digs.push_back(rem);
        cur = nxt;
    }
    if (digs.empty()) digs.push_back(0);
    int D = (int)digs.size();
    int Lmax = D + 2;

    // Coefficients c[l][j][r]: S_l(k*t + r) = sum_j c[l][j][r] * S_j(t),
    // where S_0 = f, S_l(m) = sum_{s<=m} S_{l-1}(s), f(m) = f(m-1) + f(m/k).
    vector<vector<vector<cpp_int>>> c(Lmax + 1);
    for (int l = 0; l <= Lmax; l++) {
        c[l].assign(l + 2, vector<cpp_int>(k, cpp_int(0)));
    }
    for (int r = 0; r < k; r++) {
        c[0][0][r] = r + 1 - k;
        c[0][1][r] = k;
    }
    for (int l = 1; l <= Lmax; l++) {
        for (int j = 0; j <= l; j++) {
            cpp_int P = 0;
            vector<cpp_int> Pv(k);
            for (int r = 0; r < k; r++) {
                P += c[l - 1][j][r];
                Pv[r] = P;
            }
            cpp_int Cprev = (j > 0) ? Pv[k - 1] * 0 : cpp_int(0);
            if (j > 0) {
                Cprev = 0;
                for (int r = 0; r < k; r++) Cprev += c[l - 1][j - 1][r];
            }
            for (int r = 0; r < k; r++) {
                c[l][j][r] = Pv[r] - P + Cprev;
            }
        }
        cpp_int Cprev = 0;
        for (int r = 0; r < k; r++) Cprev += c[l - 1][l][r];
        for (int r = 0; r < k; r++) c[l][l + 1][r] = Cprev;
    }

    // F(idx, L) returns S_0..S_L at m_idx = sum_{i>=idx} digs[i] * k^(i-idx).
    function<vector<cpp_int>(int, int)> F = [&](int idx, int L) -> vector<cpp_int> {
        if (idx >= D) {
            return vector<cpp_int>(L + 1, cpp_int(1));
        }
        int r = digs[idx];
        vector<cpp_int> sub = F(idx + 1, L + 1);
        vector<cpp_int> out(L + 1, cpp_int(0));
        for (int l = 0; l <= L; l++) {
            cpp_int val = 0;
            for (int j = 0; j <= l + 1; j++) {
                val += c[l][j][r] * sub[j];
            }
            out[l] = val;
        }
        return out;
    };

    cpp_int ans = F(1, 0)[0];
    return ans.to_string();
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int k = stoi(first_multiple_input[0]);

    string x = first_multiple_input[1];

    string result = solve(k, x);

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
