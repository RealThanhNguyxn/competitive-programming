#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'pSequences' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER p
 */

int pSequences(int n, int p) {
    const int MOD = 1000000007;
    long long P = p;
    vector<long long> L;
    vector<long long> R;
    vector<long long> Q;
    long long l = 1;
    while (l <= P) {
        long long q = P / l;
        long long r = P / q;
        L.push_back(l);
        R.push_back(r);
        Q.push_back(q);
        l = r + 1;
    }
    int m = (int)L.size();
    vector<int> idx(m);
    for (int k = 0; k < m; k++) {
        int lo = 0;
        int hi = m - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (R[mid] < Q[k]) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        idx[k] = lo;
    }
    vector<long long> pref(m);
    vector<long long> nextPref(m);
    for (int k = 0; k < m; k++) {
        pref[k] = R[k] % MOD;
    }
    for (int step = 1; step < n; step++) {
        long long running = 0;
        for (int k = 0; k < m; k++) {
            long long cnt = (R[k] - L[k] + 1) % MOD;
            running = (running + cnt * pref[idx[k]]) % MOD;
            nextPref[k] = running;
        }
        pref = nextPref;
    }
    return (int)pref[m - 1];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string p_temp;
    getline(cin, p_temp);

    int p = stoi(ltrim(rtrim(p_temp)));

    int result = pSequences(n, p);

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
