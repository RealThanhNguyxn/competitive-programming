#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY A as parameter.
 */

int solve(vector<int> A) {
    // Return the sum of S(S(A
    const long long MOD = 1000000007LL;
    int n = (int)A.size();
    if (n == 0) {
        return 0;
    }
    long long N = (long long)n * (n + 1) / 2;
    __int128 total128 = (__int128)N * (N + 1) / 2;
    long long totalMod = (long long)(total128 % MOD);
    vector<pair<int, int> > vp;
    vp.reserve(n);
    for (int i = 0; i < n; i++) {
        vp.push_back(make_pair(A[i], i));
    }
    sort(vp.begin(), vp.end(), [](const pair<int, int> &x, const pair<int, int> &y) {
        return x.first > y.first;
    });
    map<int, int> gaps;
    gaps[0] = n - 1;
    auto tri = [](long long g) -> long long {
        __int128 v = (__int128)g * (g + 1) * (g + 2) / 6;
        return (long long)v;
    };
    long long sumC = tri(n);
    long long ans = 0;
    int idx = 0;
    while (idx < n) {
        int curVal = vp[idx].first;
        int j = idx;
        while (j < n && vp[j].first == curVal) {
            int p = vp[j].second;
            auto it = gaps.upper_bound(p);
            --it;
            int L = it->first;
            int R = it->second;
            gaps.erase(it);
            sumC -= tri(R - L + 1);
            if (L <= p - 1) {
                gaps[L] = p - 1;
                sumC += tri(p - L);
            }
            if (p + 1 <= R) {
                gaps[p + 1] = R;
                sumC += tri(R - p);
            }
            j++;
        }
        int nextVal = 0;
        if (j < n) {
            nextVal = vp[j].first;
        }
        long long F = 0;
        auto itF = gaps.find(0);
        if (itF != gaps.end()) {
            F = (long long)itF->second + 1;
        }
        long long Lsuffix = 0;
        if (!gaps.empty()) {
            auto itL = gaps.rbegin();
            if (itL->second == n - 1) {
                Lsuffix = (long long)n - itL->first;
            }
        }
        long long S = 0;
        if (F > 1 && Lsuffix > 0) {
            long long M = min(Lsuffix, F - 1);
            __int128 term1 = (__int128)M * (Lsuffix + 1) * F;
            __int128 sumL = (__int128)M * (M + 1) / 2;
            __int128 sumL2 = (__int128)M * (M + 1) * (2 * M + 1) / 6;
            __int128 s128 = term1 - (__int128)(Lsuffix + 1 + F) * sumL + sumL2;
            S = (long long)s128;
        }
        long long Q = sumC + S;
        long long cnt = (totalMod - Q % MOD + MOD) % MOD;
        long long gapVal = (long long)curVal - nextVal;
        ans = (ans + gapVal % MOD * cnt) % MOD;
        idx = j;
    }
    return (int)ans;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));
    vector<int> A(n);

    for (int i = 0; i < n; i++) {
        int A_item;
        cin >> A_item;

        A[i] = A_item;
    }

    int result = solve(A);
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
