#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'superHero' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY power
 *  2. 2D_INTEGER_ARRAY bullets
 */

int superHero(vector<vector<int>> power, vector<vector<int>> bullets) {
    int n = (int)power.size();
    int m = (int)power[0].size();
    const int INF = 1000000000;
    const int MAXB = 1000;
    vector<int> prev(m);
    vector<int> cur(m);
    for (int j = 0; j < m; j++) {
        prev[j] = power[0][j];
    }
    vector<int> bestPrev(MAXB + 1);
    vector<int> prefMin(MAXB + 1);
    vector<int> suffMin(MAXB + 2);
    for (int i = 1; i < n; i++) {
        for (int b = 0; b <= MAXB; b++) {
            bestPrev[b] = INF;
        }
        for (int k = 0; k < m; k++) {
            int b = bullets[i - 1][k];
            if (prev[k] < bestPrev[b]) {
                bestPrev[b] = prev[k];
            }
        }
        for (int b = 0; b <= MAXB; b++) {
            int val = bestPrev[b] - b;
            if (b == 0) {
                prefMin[b] = val;
            } else {
                prefMin[b] = min(prefMin[b - 1], val);
            }
        }
        suffMin[MAXB + 1] = INF;
        for (int b = MAXB; b >= 0; b--) {
            suffMin[b] = min(suffMin[b + 1], bestPrev[b]);
        }
        for (int j = 0; j < m; j++) {
            int p = power[i][j];
            int best = suffMin[p] - p;
            if (p > 0) {
                best = min(best, prefMin[p - 1]);
            }
            cur[j] = p + best;
        }
        prev = cur;
    }
    int ans = INF;
    for (int j = 0; j < m; j++) {
        ans = min(ans, prev[j]);
    }
    return ans;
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

        int n = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        vector<vector<int>> power(n);

        for (int i = 0; i < n; i++) {
            power[i].resize(m);

            string power_row_temp_temp;
            getline(cin, power_row_temp_temp);

            vector<string> power_row_temp = split(rtrim(power_row_temp_temp));

            for (int j = 0; j < m; j++) {
                int power_row_item = stoi(power_row_temp[j]);

                power[i][j] = power_row_item;
            }
        }

        vector<vector<int>> bullets(n);

        for (int i = 0; i < n; i++) {
            bullets[i].resize(m);

            string bullets_row_temp_temp;
            getline(cin, bullets_row_temp_temp);

            vector<string> bullets_row_temp = split(rtrim(bullets_row_temp_temp));

            for (int j = 0; j < m; j++) {
                int bullets_row_item = stoi(bullets_row_temp[j]);

                bullets[i][j] = bullets_row_item;
            }
        }

        int result = superHero(power, bullets);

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
