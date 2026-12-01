#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'primeDigitSums' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER n as parameter.
 */

int primeDigitSums(int n) {
    const int MOD = 1000000007;
    static vector<int> answers;
    static vector<vector<int>> transitions;
    static vector<int> dp;
    static vector<int> ndp;
    static int computed = 0;
    if (computed == 0) {
        bool isPrime[46] = {false};
        int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43};
        for (int i = 0; i < 14; i++) {
            isPrime[primes[i]] = true;
        }
        vector<int> stateIndex(10000, -1);
        vector<array<int, 4>> states;
        for (int a = 0; a <= 9; a++) {
            for (int b = 0; b <= 9; b++) {
                for (int c = 0; c <= 9; c++) {
                    for (int d = 0; d <= 9; d++) {
                        if (isPrime[a + b + c] && isPrime[b + c + d] && isPrime[a + b + c + d]) {
                            stateIndex[a * 1000 + b * 100 + c * 10 + d] = (int)states.size();
                            states.push_back({a, b, c, d});
                        }
                    }
                }
            }
        }
        transitions.assign(states.size(), {});
        for (int s = 0; s < (int)states.size(); s++) {
            int a = states[s][0];
            int b = states[s][1];
            int c = states[s][2];
            int d = states[s][3];
            for (int e = 0; e <= 9; e++) {
                if (isPrime[c + d + e] && isPrime[b + c + d + e] && isPrime[a + b + c + d + e]) {
                    int nxt = stateIndex[b * 1000 + c * 100 + d * 10 + e];
                    transitions[s].push_back(nxt);
                }
            }
        }
        answers.assign(400001, 0);
        answers[1] = 9;
        answers[2] = 90;
        int count3 = 0;
        for (int a = 1; a <= 9; a++) {
            for (int b = 0; b <= 9; b++) {
                for (int c = 0; c <= 9; c++) {
                    if (isPrime[a + b + c]) {
                        count3++;
                    }
                }
            }
        }
        answers[3] = count3;
        dp.assign(states.size(), 0);
        ndp.assign(states.size(), 0);
        int count4 = 0;
        for (int s = 0; s < (int)states.size(); s++) {
            if (states[s][0] != 0) {
                dp[s] = 1;
                count4++;
            }
        }
        answers[4] = count4;
        computed = 4;
    }
    while (computed < n) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int s = 0; s < (int)dp.size(); s++) {
            if (dp[s] == 0) {
                continue;
            }
            for (int t = 0; t < (int)transitions[s].size(); t++) {
                int nxt = transitions[s][t];
                ndp[nxt] = (ndp[nxt] + dp[s]) % MOD;
            }
        }
        dp.swap(ndp);
        computed++;
        long long total = 0;
        for (int s = 0; s < (int)dp.size(); s++) {
            total += dp[s];
        }
        answers[computed] = (int)(total % MOD);
    }
    return answers[n];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        int result = primeDigitSums(n);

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
