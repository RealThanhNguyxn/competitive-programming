#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'swapPermutation' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER k
 */

vector<int> swapPermutation(int n, int k) {
    const int MOD = 1000000007;
    vector<int> prev(k + 1, 0);
    vector<int> cur(k + 1, 0);
    vector<int> pref(k + 1, 0);
    prev[0] = 1;
    for (int i = 2; i <= n; i++) {
        pref[0] = prev[0];
        for (int j = 1; j <= k; j++) {
            pref[j] = pref[j - 1] + prev[j];
            if (pref[j] >= MOD) {
                pref[j] -= MOD;
            }
        }
        for (int j = 0; j <= k; j++) {
            int val = pref[j];
            if (j - i >= 0) {
                val -= pref[j - i];
                if (val < 0) {
                    val += MOD;
                }
            }
            cur[j] = val;
        }
        prev = cur;
    }
    long long s1 = 0;
    for (int j = 0; j <= k; j++) {
        if ((k - j) % 2 == 0) {
            s1 += prev[j];
        }
    }
    s1 %= MOD;
    vector<int> stirPrev(n + 1, 0);
    vector<int> stirCur(n + 1, 0);
    stirPrev[0] = 1;
    for (int i = 1; i <= n; i++) {
        int lo = max(1, i - k);
        for (int j = lo; j <= i; j++) {
            long long val = stirPrev[j - 1] + (long long)(i - 1) * stirPrev[j];
            stirCur[j] = (int)(val % MOD);
        }
        stirPrev = stirCur;
        fill(stirCur.begin(), stirCur.end(), 0);
    }
    long long s2 = 0;
    for (int j = max(0, n - k); j <= n; j++) {
        s2 += stirPrev[j];
    }
    s2 %= MOD;
    vector<int> answer;
    answer.push_back((int)s1);
    answer.push_back((int)s2);
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string nk_temp;
    getline(cin, nk_temp);

    vector<string> nk = split(rtrim(nk_temp));

    int n = stoi(nk[0]);

    int k = stoi(nk[1]);

    vector<int> result = swapPermutation(n, k);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << " ";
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
