#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'half' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER n as parameter.
 */

int half(int n) {
    int xorsum = 0;
    for (int v = 1; v <= 31; v++) {
        long long lo = 1LL << (v - 1);
        if (lo > n) {
            break;
        }
        long long hi = (1LL << v) - 1;
        if (hi > n) {
            hi = n;
        }
        long long cnt = hi - lo + 1;
        if (cnt % 2 == 1) {
            xorsum ^= v;
        }
    }
    if (xorsum == 0) {
        return 0;
    }
    long long best = -1;
    for (int v = 1; v <= 31; v++) {
        long long lo = 1LL << (v - 1);
        if (lo > n) {
            break;
        }
        int vp = xorsum ^ v;
        if (vp >= v) {
            continue;
        }
        long long destroyed;
        if (vp == v - 1 && v >= 2) {
            destroyed = 1LL << (v - 2);
        } else {
            destroyed = (1LL << (v - 1)) - (1LL << vp) + 1;
        }
        if (best == -1 || destroyed < best) {
            best = destroyed;
        }
    }
    return (int)best;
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

        int result = half(n);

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
