#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'coveringStains' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. 2D_INTEGER_ARRAY coordinates
 */

int coveringStains(int k, vector<vector<int>> coordinates) {
    const int MOD = 1000000007;
    int n = (int)coordinates.size();
    int minX = coordinates[0][0];
    int maxX = coordinates[0][0];
    int minY = coordinates[0][1];
    int maxY = coordinates[0][1];
    for (int i = 0; i < n; i++) {
        minX = min(minX, coordinates[i][0]);
        maxX = max(maxX, coordinates[i][0]);
        minY = min(minY, coordinates[i][1]);
        maxY = max(maxY, coordinates[i][1]);
    }
    if (minX == maxX || minY == maxY) {
        return 0;
    }
    int a = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    int lb = 0;
    int lt = 0;
    int rb = 0;
    int rt = 0;
    for (int i = 0; i < n; i++) {
        int x = coordinates[i][0];
        int y = coordinates[i][1];
        if (x == minX) {
            a++;
        }
        if (x == maxX) {
            b++;
        }
        if (y == minY) {
            c++;
        }
        if (y == maxY) {
            d++;
        }
        if (x == minX && y == minY) {
            lb++;
        }
        if (x == minX && y == maxY) {
            lt++;
        }
        if (x == maxX && y == minY) {
            rb++;
        }
        if (x == maxX && y == maxY) {
            rt++;
        }
    }
    vector<vector<int>> C(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i <= n; i++) {
        C[i][0] = 1;
        C[i][i] = 1;
        for (int j = 1; j < i; j++) {
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
    }
    auto f = [&](int u) -> long long {
        if (u < 0 || u > k || u > n) {
            return 0;
        }
        return C[n - u][k - u];
    };
    long long ans = 0;
    ans += f(a) + f(b) + f(c) + f(d);
    ans -= f(a + b) + f(c + d) + f(a + c - lb) + f(a + d - lt) + f(b + c - rb) + f(b + d - rt);
    ans += f(a + b + c - lb - rb) + f(a + b + d - lt - rt) + f(a + c + d - lb - lt) + f(b + c + d - rb - rt);
    ans -= f(a + b + c + d - lb - lt - rb - rt);
    ans %= MOD;
    if (ans < 0) {
        ans += MOD;
    }
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    vector<vector<int>> coordinates(n);

    for (int i = 0; i < n; i++) {
        coordinates[i].resize(2);

        string coordinates_row_temp_temp;
        getline(cin, coordinates_row_temp_temp);

        vector<string> coordinates_row_temp = split(rtrim(coordinates_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int coordinates_row_item = stoi(coordinates_row_temp[j]);

            coordinates[i][j] = coordinates_row_item;
        }
    }

    int result = coveringStains(k, coordinates);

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
