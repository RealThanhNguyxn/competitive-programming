#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'twosCompliment' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. LONG_INTEGER a
 *  2. LONG_INTEGER b
 */

long twosCompliment(long a, long b) {
    auto countOnesUpTo = [](long long n) {
        if (n <= 0) {
            return 0LL;
        }
        long long total = 0;
        for (int i = 0; i < 32; i++) {
            long long block = 1LL << i;
            long long cycle = block << 1;
            long long full = (n + 1) / cycle;
            total += full * block;
            long long rem = (n + 1) % cycle;
            if (rem > block) {
                total += rem - block;
            }
        }
        return total;
    };
    long long lo = (long long)a;
    long long hi = (long long)b;
    long long ans = 0;
    if (lo < 0) {
        long long negHi = hi;
        if (negHi > -1) {
            negHi = -1;
        }
        long long leftK = -negHi;
        long long rightK = -lo;
        long long cnt = rightK - leftK + 1;
        long long sub = countOnesUpTo(rightK - 1) - countOnesUpTo(leftK - 2);
        ans += 32LL * cnt - sub;
    }
    if (hi >= 0) {
        long long posLo = lo;
        if (posLo < 0) {
            posLo = 0;
        }
        ans += countOnesUpTo(hi) - countOnesUpTo(posLo - 1);
    }
    return (long)ans;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        long a = stol(first_multiple_input[0]);

        long b = stol(first_multiple_input[1]);

        long result = twosCompliment(a, b);

        fout << result << "\n";
    }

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
