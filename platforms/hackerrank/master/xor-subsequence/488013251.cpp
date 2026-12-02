#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'xorSubsequence' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts LONG_INTEGER_ARRAY a as parameter.
 */

vector<long long> xorSubsequence(vector<long> a) {
    int n = (int)a.size();
    const int M = 65536;
    vector<long long> f(M, 0);
    int prefix = 0;
    f[0]++;
    for (int i = 0; i < n; i++) {
        prefix ^= (int)a[i];
        f[prefix]++;
    }
    auto fwht = [&](vector<long long> &v) {
        for (int len = 1; len < M; len <<= 1) {
            for (int i = 0; i < M; i += len << 1) {
                for (int j = 0; j < len; j++) {
                    long long u = v[i + j];
                    long long w = v[i + j + len];
                    v[i + j] = u + w;
                    v[i + j + len] = u - w;
                }
            }
        }
    };
    fwht(f);
    for (int i = 0; i < M; i++) {
        f[i] = f[i] * f[i];
    }
    fwht(f);
    for (int i = 0; i < M; i++) {
        f[i] /= M;
    }
    long long bestVal = 0;
    long long bestFreq = -1;
    for (int v = 0; v < M; v++) {
        long long freq = 0;
        if (v == 0) {
            freq = (f[v] - (n + 1)) / 2;
        } else {
            freq = f[v] / 2;
        }
        if (freq > bestFreq) {
            bestFreq = freq;
            bestVal = v;
        }
    }
    vector<long long> ans;
    ans.push_back(bestVal);
    ans.push_back(bestFreq);
    return ans;
}

int main()
{    ofstream fout(getenv("OUTPUT_PATH"));

    string a_count_temp;
    getline(cin, a_count_temp);

    int a_count = stoi(ltrim(rtrim(a_count_temp)));

    vector<long> a(a_count);

    for (int i = 0; i < a_count; i++) {
        string a_item_temp;
        getline(cin, a_item_temp);

        long a_item = stol(ltrim(rtrim(a_item_temp)));

        a[i] = a_item;
    }

    vector<long long> result = xorSubsequence(a);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << " ";        }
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
