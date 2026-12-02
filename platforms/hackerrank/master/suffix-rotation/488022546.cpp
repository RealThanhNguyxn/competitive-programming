#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



int main()
{
    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string s;
        getline(cin, s);

        int n = (int)s.size();
        const int INF = 1000000000;
        vector<int> dp(n, INF);
        int answer = 0;
        if (n == 0) {
            answer = 0;
        } else {
            dp[0] = 0;
            bool done = false;
            for (char c = 'a'; c <= 'z' && !done; c++) {
                vector<int> R;
                for (int i = 0; i < n; i++) {
                    if (s[i] >= c) {
                        R.push_back(i);
                    }
                }
                if (R.empty()) {
                    break;
                }
                bool hasGreater = false;
                for (int idx : R) {
                    if (s[idx] > c) {
                        hasGreater = true;
                        break;
                    }
                }
                if (!hasGreater) {
                    int best = INF;
                    for (int idx : R) {
                        if (dp[idx] < best) {
                            best = dp[idx];
                        }
                    }
                    answer = best;
                    done = true;
                    break;
                }
                int m = (int)R.size();
                vector<int> blockStarts;
                vector<int> blockNext;
                for (int i = 0; i < m; i++) {
                    int pos = R[i];
                    if (s[pos] != c) {
                        continue;
                    }
                    int prevPos = R[(i - 1 + m) % m];
                    if (s[prevPos] > c) {
                        blockStarts.push_back(pos);
                        int j = i;
                        while (s[R[j % m]] == c) {
                            j++;
                        }
                        blockNext.push_back(R[j % m]);
                    }
                }
                int B = (int)blockStarts.size();
                if (B == 0) {
                    continue;
                }
                int minDPall = INF;
                for (int idx : R) {
                    if (dp[idx] < minDPall) {
                        minDPall = dp[idx];
                    }
                }
                vector<int> startDP(B, INF);
                for (int b = 0; b < B; b++) {
                    startDP[b] = dp[blockStarts[b]];
                }
                vector<int> dpNext(n, INF);
                if (B == 1) {
                    int best = minDPall + 1;
                    if (startDP[0] < best) {
                        best = startDP[0];
                    }
                    dpNext[blockNext[0]] = best;
                } else {
                    vector<int> prefMin(B, INF);
                    vector<int> suffMin(B, INF);
                    for (int b = 0; b < B; b++) {
                        prefMin[b] = startDP[b];
                        if (b > 0 && prefMin[b - 1] < prefMin[b]) {
                            prefMin[b] = prefMin[b - 1];
                        }
                    }
                    for (int b = B - 1; b >= 0; b--) {
                        suffMin[b] = startDP[b];
                        if (b + 1 < B && suffMin[b + 1] < suffMin[b]) {
                            suffMin[b] = suffMin[b + 1];
                        }
                    }
                    for (int lb = 0; lb < B; lb++) {
                        int eligibleMin = INF;
                        if (lb > 0 && prefMin[lb - 1] < eligibleMin) {
                            eligibleMin = prefMin[lb - 1];
                        }
                        if (lb + 1 < B && suffMin[lb + 1] < eligibleMin) {
                            eligibleMin = suffMin[lb + 1];
                        }
                        int best = minDPall + B;
                        if (eligibleMin < INF && eligibleMin + B - 1 < best) {
                            best = eligibleMin + B - 1;
                        }
                        int fp = blockNext[lb];
                        if (best < dpNext[fp]) {
                            dpNext[fp] = best;
                        }
                    }
                }
                dp = dpNext;
            }
            if (!done) {
                int best = INF;
                for (int i = 0; i < n; i++) {
                    if (dp[i] < best) {
                        best = dp[i];
                    }
                }
                answer = best;
            }
        }
        cout << answer << '\n';
    }

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(        s.begin(),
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
