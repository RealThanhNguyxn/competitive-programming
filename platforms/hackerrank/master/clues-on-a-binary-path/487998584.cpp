#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'cluesOnBinaryPath' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER d
 *  3. 2D_INTEGER_ARRAY roads
 */

int cluesOnBinaryPath(int n, int d, vector<vector<int>> roads) {
    vector<bitset<90>> adj0(n);
    vector<bitset<90>> adj1(n);
    for (size_t i = 0; i < roads.size(); i++) {
        int u = roads[i][0] - 1;
        int v = roads[i][1] - 1;
        int c = roads[i][2];
        if (c == 0) {
            adj0[u].set(v);
            adj0[v].set(u);
        } else {
            adj1[u].set(v);
            adj1[v].set(u);
        }
    }
    int d1 = d / 2;
    int d2 = d - d1;
    int total1 = 1 << d1;
    int total2 = 1 << d2;
    vector<bitset<90>> F(total1);
    for (int mask = 0; mask < total1; mask++) {
        bitset<90> cur;
        cur.set(0);
        for (int p = 0; p < d1; p++) {
            int b = (mask >> p) & 1;
            bitset<90> nxt;
            for (int u = 0; u < n; u++) {
                if (cur.test(u)) {
                    if (b == 0) {
                        nxt |= adj0[u];
                    } else {
                        nxt |= adj1[u];
                    }
                }
            }
            cur = nxt;
        }
        F[mask] = cur;
    }
    vector<bitset<90>> B(total2);
    for (int mask = 0; mask < total2; mask++) {
        bitset<90> cur;
        for (int u = 0; u < n; u++) {
            cur.set(u);
        }
        for (int p = d2 - 1; p >= 0; p--) {
            int b = (mask >> p) & 1;
            bitset<90> nxt;
            for (int u = 0; u < n; u++) {
                if (cur.test(u)) {
                    if (b == 0) {
                        nxt |= adj0[u];
                    } else {
                        nxt |= adj1[u];
                    }
                }
            }
            cur = nxt;
        }
        B[mask] = cur;
    }
    int ans = 0;
    for (int i = 0; i < total1; i++) {
        if (F[i].none()) {
            continue;
        }
        for (int j = 0; j < total2; j++) {
            if ((F[i] & B[j]).any()) {
                ans++;
            }
        }
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int d = stoi(first_multiple_input[2]);

    vector<vector<int>> roads(m);

    for (int i = 0; i < m; i++) {
        roads[i].resize(3);

        string roads_row_temp_temp;
        getline(cin, roads_row_temp_temp);

        vector<string> roads_row_temp = split(rtrim(roads_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int roads_row_item = stoi(roads_row_temp[j]);

            roads[i][j] = roads_row_item;
        }
    }

    int result = cluesOnBinaryPath(n, d, roads);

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
