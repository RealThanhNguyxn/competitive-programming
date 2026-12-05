#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'matrixLand' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts 2D_INTEGER_ARRAY A as parameter.
 */

int matrixLand(vector<vector<int>> A) {
    int n = (int)A.size();
    int m = (int)A[0].size();
    vector<long long> up(m, 0);
    vector<long long> pref(m + 1, 0);
    vector<long long> minPref(m, 0);
    vector<long long> maxPref(m + 2, 0);
    vector<long long> leftBest(m, 0);
    vector<long long> rightBest(m, 0);
    vector<long long> nxt(m, 0);
    long long answer = 0;
    for (int i = 0; i < n; i++) {
        pref[0] = 0;
        for (int j = 0; j < m; j++) {
            pref[j + 1] = pref[j] + A[i][j];
        }
        for (int j = 0; j < m; j++) {
            if (j == 0) {
                minPref[j] = pref[0];
            } else {
                minPref[j] = min(minPref[j - 1], pref[j]);
            }
        }
        maxPref[m + 1] = LLONG_MIN / 4;
        for (int t = m; t >= 0; t--) {
            maxPref[t] = max(maxPref[t + 1], pref[t]);
        }
        if (i == n - 1) {
            answer = LLONG_MIN / 4;
            for (int j = 0; j < m; j++) {
                long long cand = up[j] - minPref[j] + maxPref[j + 1];
                if (cand > answer) {
                    answer = cand;
                }
            }
        } else {
            for (int j = 0; j < m; j++) {
                long long v = up[j] - minPref[j];
                if (j == 0 || v > leftBest[j - 1]) {
                    leftBest[j] = v;
                } else {
                    leftBest[j] = leftBest[j - 1];
                }
            }
            for (int j = m - 1; j >= 0; j--) {
                long long v = up[j] + maxPref[j + 1];
                if (j == m - 1 || v > rightBest[j + 1]) {
                    rightBest[j] = v;
                } else {
                    rightBest[j] = rightBest[j + 1];
                }
            }
            for (int e = 0; e < m; e++) {
                long long a = maxPref[e + 1] + leftBest[e];
                long long b = rightBest[e] - minPref[e];
                nxt[e] = max(a, b);
            }
            up = nxt;
        }
    }
    return (int)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> A(n);

    for (int i = 0; i < n; i++) {
        A[i].resize(m);

        string A_row_temp_temp;
        getline(cin, A_row_temp_temp);

        vector<string> A_row_temp = split(rtrim(A_row_temp_temp));

        for (int j = 0; j < m; j++) {
            int A_row_item = stoi(A_row_temp[j]);

            A[i][j] = A_row_item;
        }
    }

    int result = matrixLand(A);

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
