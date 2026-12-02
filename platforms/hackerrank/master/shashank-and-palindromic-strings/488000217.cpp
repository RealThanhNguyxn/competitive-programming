#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'palindromicStrings' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING_ARRAY a as parameter.
 */

int palindromicStrings(vector<string> a) {
    const int MOD = 1000000007;
    int n = (int)a.size();
    vector<int> len(n);
    for (int i = 0; i < n; i++) {
        len[i] = (int)a[i].size();
    }
    vector<vector<vector<int>>> pal(n);
    for (int i = 0; i < n; i++) {
        int m = len[i];
        pal[i].assign(m, vector<int>(m, 0));
        for (int l = 0; l < m; l++) {
            pal[i][l][l] = 2;
        }
        for (int L = 2; L <= m; L++) {
            for (int l = 0; l + L - 1 < m; l++) {
                int r = l + L - 1;
                int mid = (l + 1 <= r - 1) ? pal[i][l + 1][r - 1] : 1;
                long long v = (long long)pal[i][l + 1][r] + pal[i][l][r - 1] - mid;
                if (a[i][l] == a[i][r]) {
                    v += mid;
                }
                v %= MOD;
                if (v < 0) {
                    v += MOD;
                }
                pal[i][l][r] = (int)v;
            }
        }
    }
    auto getPal = [&](int i, int l, int r) -> int {
        if (l > r) {
            return 1;
        }
        return pal[i][l][r];
    };
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(n));
    auto idx = [&](int i, int j, int p, int qq, int f) -> int {
        return ((p * (len[j] + 1) + qq) * 4 + f);
    };
    for (int i = 0; i < n; i++) {
        dp[i][i].assign((len[i] + 1) * (len[i] + 1) * 4, 0);
        for (int p = 0; p <= len[i]; p++) {
            for (int qq = 0; qq <= len[i]; qq++) {
                int base = getPal(i, p, qq - 1);
                for (int f = 0; f < 4; f++) {
                    int hl = f / 2;
                    int hr = f % 2;
                    int v = base - ((hl || hr) ? 0 : 1);
                    dp[i][i][idx(i, i, p, qq, f)] = v;
                }
            }
        }
    }
    for (int d = 1; d < n; d++) {
        for (int i = 0; i + d < n; i++) {
            int j = i + d;
            int li = len[i];
            int lj = len[j];
            dp[i][j].assign((li + 1) * (lj + 1) * 4, 0);
            int c4 = (d == 1) ? 1 : dp[i + 1][j - 1][idx(i + 1, j - 1, 0, len[j - 1], 0)];
            vector<vector<int>> H(li + 1, vector<int>(lj + 1, 0));
            for (int p = li; p >= 0; p--) {
                for (int qq = 0; qq <= lj; qq++) {
                    int h = 0;
                    if (p < li && qq >= 1) {
                        long long hv = (long long)H[p + 1][qq] + H[p][qq - 1] - H[p + 1][qq - 1];
                        if (a[i][p] == a[j][qq - 1]) {
                            hv += dp[i][j][idx(i, j, p + 1, qq - 1, 3)];
                        }
                        hv %= MOD;
                        if (hv < 0) {
                            hv += MOD;
                        }
                        h = (int)hv;
                    }
                    H[p][qq] = h;
                    int c2 = dp[i + 1][j][idx(i + 1, j, 0, qq, 1)];
                    int c3 = dp[i][j - 1][idx(i, j - 1, p, len[j - 1], 2)];
                    long long v = (long long)h + c2 + c3 - c4;
                    v %= MOD;
                    if (v < 0) {
                        v += MOD;
                    }
                    dp[i][j][idx(i, j, p, qq, 3)] = (int)v;
                }
            }
            for (int p = 0; p <= li; p++) {
                for (int qq = 0; qq <= lj; qq++) {
                    for (int f = 0; f < 3; f++) {
                        int hl = f / 2;
                        int hr = f % 2;
                        long long v = H[p][qq];
                        if (hl) {
                            v += dp[i + 1][j][idx(i + 1, j, 0, qq, hr)];
                        }
                        if (hr) {
                            v += dp[i][j - 1][idx(i, j - 1, p, len[j - 1], hl * 2)];
                        }
                        v %= MOD;
                        if (v < 0) {
                            v += MOD;
                        }
                        dp[i][j][idx(i, j, p, qq, f)] = (int)v;
                    }
                }
            }
        }
    }
    return dp[0][n - 1][idx(0, n - 1, 0, len[n - 1], 0)];

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string a_count_temp;
        getline(cin, a_count_temp);

        int a_count = stoi(ltrim(rtrim(a_count_temp)));

        vector<string> a(a_count);

        for (int i = 0; i < a_count; i++) {
            string a_item;
            getline(cin, a_item);

            a[i] = a_item;
        }

        int result = palindromicStrings(a);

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
