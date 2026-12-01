#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'redJohn' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER n as parameter.
 */

int redJohn(int n) {
    vector<long long> ways(n + 1, 0);
    ways[0] = 1;
    for (int i = 1; i <= n; i++) {
        ways[i] = ways[i - 1];
        if (i >= 4) {
            ways[i] += ways[i - 4];
        }
    }
    long long m = ways[n];
    if (m < 2) {
        return 0;
    }
    vector<bool> isPrime((size_t)m + 1, true);
    isPrime[0] = false;
    isPrime[1] = false;
    for (long long p = 2; p * p <= m; p++) {
        if (isPrime[(size_t)p]) {
            for (long long q = p * p; q <= m; q += p) {
                isPrime[(size_t)q] = false;
            }
        }
    }
    int count = 0;
    for (long long i = 2; i <= m; i++) {
        if (isPrime[(size_t)i]) {
            count++;
        }
    }
    return count;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        int result = redJohn(n);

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
