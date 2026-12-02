#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'unfairGame' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY s as parameter.
 */

long unfairGame(vector<int> s) {
    int n = (int)s.size();
    int size = 1 << n;
    int fullMask = size - 1;
    long long sumS = 0;
    for (int i = 0; i < n; i++) {
        sumS += s[i];
    }
    const long long INF = (long long)4e18;
    vector<int> popcnt(size, 0);
    for (int m = 1; m < size; m++) {
        popcnt[m] = popcnt[m >> 1] + (m & 1);
    }
    vector<long long> dp(size, INF);
    vector<long long> ndp(size, INF);
    vector<long long> val(size, INF);
    vector<long long> H0(size, INF);
    vector<long long> H1(size, INF);
    vector<long long> G0(size, INF);
    vector<long long> G1(size, INF);
    dp[fullMask] = 0;
    for (int b = 32; b >= 0; b--) {
        int Ab = 0;
        for (int i = 0; i < n; i++) {
            if (((long long)s[i] >> b) & 1LL) {
                Ab |= (1 << i);
            }
        }
        int Zb = fullMask ^ Ab;
        long long pow2 = 1LL << b;
        for (int m = 0; m < size; m++) {
            if (dp[m] >= INF / 2) {
                val[m] = INF;
            } else {
                val[m] = dp[m] + pow2 * popcnt[m];
            }
        }
        for (int m = 0; m < size; m++) {
            if (popcnt[m] % 2 == 0) {
                H0[m] = val[m];
                H1[m] = INF;
            } else {
                H0[m] = INF;
                H1[m] = val[m];
            }
            G0[m] = H0[m];
            G1[m] = H1[m];
        }
        G0[fullMask] = INF;
        G1[fullMask] = INF;
        for (int j = 0; j < n; j++) {
            if (!(Zb & (1 << j))) {
                continue;
            }
            for (int m = 0; m < size; m++) {
                if (!(m & (1 << j))) {
                    int m2 = m | (1 << j);
                    if (H0[m2] < H0[m]) {
                        H0[m] = H0[m2];
                    }
                    if (H1[m2] < H1[m]) {
                        H1[m] = H1[m2];
                    }
                    if (G0[m2] < G0[m]) {
                        G0[m] = G0[m2];
                    }
                    if (G1[m2] < G1[m]) {
                        G1[m] = G1[m2];
                    }
                }
            }
        }
        for (int nm = 0; nm < size; nm++) {
            int inter = popcnt[nm & Ab];
            int needPar = (popcnt[nm] - inter) & 1;
            long long best = (needPar == 0 ? H0[nm] : H1[nm]);
            long long alt = (needPar == 0 ? G1[nm] : G0[nm]);
            if (alt < INF / 2) {
                alt += pow2;
            }
            if (alt < best) {
                best = alt;
            }
            if (best >= INF / 2) {
                ndp[nm] = INF;
            } else {
                ndp[nm] = pow2 * (inter - popcnt[nm]) + best;
            }
        }
        dp.swap(ndp);
    }
    long long best = INF;
    for (int m = 0; m < size; m++) {
        if (dp[m] < best) {
            best = dp[m];
        }
    }
    return (long)(best - sumS);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string s_count_temp;
        getline(cin, s_count_temp);

        int s_count = stoi(ltrim(rtrim(s_count_temp)));

        string s_temp_temp;
        getline(cin, s_temp_temp);

        vector<string> s_temp = split(rtrim(s_temp_temp));

        vector<int> s(s_count);

        for (int i = 0; i < s_count; i++) {
            int s_item = stoi(s_temp[i]);

            s[i] = s_item;
        }

        long result = unfairGame(s);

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
