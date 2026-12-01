#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'longestPalindromicSubsequence' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING s
 *  2. INTEGER k
 */

int longestPalindromicSubsequence(string s, int k) {
    int n = (int)s.size();
    if (k == 0) {
        return 26 * (n + 1);
    }
    if (k >= 3) {
        return 0;
    }
    vector<short> f(n * n, 0);
    auto F = [&](int i, int j) -> short& {
        return f[i * n + j];
    };
    for (int i = 0; i < n; i++) {
        F(i, i) = 1;
    }
    for (int len = 2; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            if (s[i] == s[j]) {
                short inner = (len == 2) ? 0 : F(i + 1, j - 1);
                F(i, j) = inner + 2;
            } else {
                F(i, j) = max(F(i + 1, j), F(i, j - 1));
            }
        }
    }
    int L = F(0, n - 1);
    vector<array<int, 26>> nxt(n + 2);
    for (int c = 0; c < 26; c++) {
        nxt[n][c] = -1;
        nxt[n + 1][c] = -1;
    }
    for (int i = n - 1; i >= 0; i--) {
        nxt[i] = nxt[i + 1];
        nxt[i][s[i] - 'a'] = i;
    }
    int N1 = n + 1;
    vector<short> cross(N1 * N1, 0);
    auto CR = [&](int i, int j) -> short& {
        return cross[i * N1 + j];
    };
    for (int i = 1; i <= n; i++) {
        for (int j = i; j <= n; j++) {
            short best = CR(i - 1, j);
            int t = (j <= n - 1) ? nxt[j][s[i - 1] - 'a'] : -1;
            if (t != -1) {
                short cand = CR(i - 1, t + 1) + 1;
                if (cand > best) {
                    best = cand;
                }
            }
            CR(i, j) = best;
        }
    }
    int need = L + k;
    int ans = 0;
    vector<short> bestR(26);
    vector<short> bestL(26);
    for (int p = 0; p <= n; p++) {
        int centerVal = 1 + 2 * CR(p, p);
        for (int c = 0; c < 26; c++) {
            bestR[c] = -1;
            bestL[c] = -1;
        }
        for (int q = p; q < n; q++) {
            int c = s[q] - 'a';
            int fv = (q == p) ? 0 : F(p, q - 1);
            int val = 2 + fv + 2 * CR(p, q + 1);
            if (val > bestR[c]) {
                bestR[c] = (short)val;
            }
        }
        for (int q = 0; q < p; q++) {
            int c = s[q] - 'a';
            int fv = (q + 1 > p - 1) ? 0 : F(q + 1, p - 1);
            int val = 2 + fv + 2 * CR(q, p);
            if (val > bestL[c]) {
                bestL[c] = (short)val;
            }
        }
        for (int c = 0; c < 26; c++) {
            int best = centerVal;
            if (bestR[c] > best) {
                best = bestR[c];
            }
            if (bestL[c] > best) {
                best = bestL[c];
            }
            if (best >= need) {
                ans++;
            }
        }
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int k = stoi(first_multiple_input[1]);

        string s;
        getline(cin, s);

        int result = longestPalindromicSubsequence(s, k);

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
