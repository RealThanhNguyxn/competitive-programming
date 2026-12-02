#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'stoneGame' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY p as parameter.
 */

int stoneGame(vector<int> p) {
    const long long MOD = 1000000007LL;
    const long long INV2 = 500000004LL;
    auto modPow = [&](long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1LL) {
                res = res * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1;
        }
        return res;
    };
    auto computeF = [&](vector<long long> v) {
        long long result = 0;
        while (true) {
            long long mx = 0;
            for (int i = 0; i < (int)v.size(); i++) {
                if (v[i] > mx) {
                    mx = v[i];
                }
            }
            if (mx == 0) {
                result = (result + 1) % MOD;
                break;
            }
            int B = 0;
            long long tmp = mx;
            while (tmp > 0) {
                B++;
                tmp >>= 1;
            }
            long long half = 1LL << (B - 1);
            long long prodSmall = 1;
            long long prodBigPlus = 1;
            long long prodBigMinus = 1;
            long long prodA = 1;
            int c = 0;
            vector<long long> w;
            for (int i = 0; i < (int)v.size(); i++) {
                if (v[i] >= half) {
                    c++;
                    prodBigPlus = prodBigPlus * ((v[i] + 1) % MOD) % MOD;
                    prodBigMinus = prodBigMinus * ((2 * half - v[i] - 1) % MOD) % MOD;
                    prodA = prodA * ((v[i] - half + 1) % MOD) % MOD;
                    w.push_back(v[i] - half);
                } else {
                    prodSmall = prodSmall * ((v[i] + 1) % MOD) % MOD;
                    w.push_back(v[i]);
                }
            }
            long long sumEven = (prodBigPlus + prodBigMinus) % MOD * INV2 % MOD;
            long long bracket = sumEven;
            if (c % 2 == 0) {
                bracket = (bracket - prodA + MOD) % MOD;
            }
            long long invHalf = modPow(half, MOD - 2);
            long long s1 = prodSmall * bracket % MOD * invHalf % MOD;
            result = (result + s1) % MOD;
            if (c % 2 == 1) {
                break;
            }
            v = w;
        }
        return result;
    };
    vector<long long> pv;
    vector<long long> pm1;
    for (int i = 0; i < (int)p.size(); i++) {
        pv.push_back((long long)p[i]);
        pm1.push_back((long long)p[i] - 1);
    }
    long long ans = (computeF(pv) - computeF(pm1) + MOD) % MOD;
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string p_count_temp;
    getline(cin, p_count_temp);

    int p_count = stoi(ltrim(rtrim(p_count_temp)));

    string p_temp_temp;
    getline(cin, p_temp_temp);

    vector<string> p_temp = split(rtrim(p_temp_temp));

    vector<int> p(p_count);

    for (int i = 0; i < p_count; i++) {
        int p_item = stoi(p_temp[i]);

        p[i] = p_item;
    }

    int result = stoneGame(p);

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
