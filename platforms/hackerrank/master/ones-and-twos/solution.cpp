#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'onesAndTwos' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER a
 *  2. INTEGER b
 */

int onesAndTwos(int a, int b) {
    const int MOD = 1000000007;
    const int BMAX = 1000;
    const int CAPVAL = 500000001;
    static bool initialized = false;
    static int gapVal[440];
    static int prefW[1001][440];
    static int suffC[1001][440];
    static int NV = 0;
    if (!initialized) {
        initialized = true;
        const int INF_INT = 2000000000;
        int dp[436];
        for (int w = 0; w <= 435; w++) {
            dp[w] = INF_INT;
        }
        dp[0] = 0;
        for (int j = 0; j <= 28; j++) {
            int cost = j + 1;
            int val = 1 << j;
            for (int w = 435 - cost; w >= 0; w--) {
                if (dp[w] != INF_INT && dp[w] + val < dp[w + cost]) {
                    dp[w + cost] = dp[w] + val;
                }
            }
        }
        int h[436];
        int best = INF_INT;
        for (int k = 435; k >= 0; k--) {
            if (dp[k] < best) {
                best = dp[k];
            }
            h[k] = best;
        }
        int kmax = 0;
        for (int k = 0; k <= 435; k++) {
            if (h[k] < 500000000) {
                kmax = k;
            }
        }
        NV = kmax + 2;
        for (int k = 0; k <= kmax; k++) {
            gapVal[k] = 1 + h[k];
        }
        gapVal[kmax + 1] = CAPVAL;
        static int cnt[1001][440];
        for (int i = 0; i <= BMAX; i++) {
            for (int j = 0; j < NV; j++) {
                cnt[i][j] = 0;
            }
        }
        for (int L = 1; L <= BMAX; L++) {
            for (int B = BMAX; B >= L; B--) {
                int* rowB = cnt[B];
                int* rowBmL = cnt[B - L];
                for (int j = 0; j < NV; j++) {
                    int s = rowB[j] + rowBmL[j];
                    if (s >= MOD) {
                        s -= MOD;
                    }
                    rowB[j] = s;
                }
                int K = (L - 1) * L / 2 - B;
                int idx;
                if (K <= 0) {
                    idx = 0;
                } else if (K > kmax) {
                    idx = kmax + 1;
                } else {
                    idx = K;
                }
                rowB[idx] += 1;
                if (rowB[idx] >= MOD) {
                    rowB[idx] -= MOD;
                }
            }
        }
        for (int B = 0; B <= BMAX; B++) {
            long long acc = 0;
            for (int j = 0; j < NV; j++) {
                acc = (acc + (long long)cnt[B][j] * ((2LL * gapVal[j]) % MOD)) % MOD;
                prefW[B][j] = (int)acc;
            }
            acc = 0;
            for (int j = NV - 1; j >= 0; j--) {
                acc += cnt[B][j];
                suffC[B][j] = (int)(acc % MOD);
            }
        }
    }
    int t = a + 1;
    int lo = 0;
    int hi = NV - 1;
    int m = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (2LL * gapVal[mid] <= t) {
            m = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    long long ans = a;
    if (m >= 0) {
        ans += prefW[b][m];
    }
    if (m + 1 < NV) {
        ans += (long long)suffC[b][m + 1] * (t % MOD);
    }
    return (int)(ans % MOD);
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

        int a = stoi(first_multiple_input[0]);

        int b = stoi(first_multiple_input[1]);

        int result = onesAndTwos(a, b);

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
