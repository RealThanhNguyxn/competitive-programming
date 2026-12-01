#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'candlesCounting' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. 2D_INTEGER_ARRAY candles
 */

int candlesCounting(int k, vector<vector<int>> candles) {
    const int MOD = 1000000007;
    int masks = 1 << k;
    int maxH = 0;
    for (int i = 0; i < (int)candles.size(); i++) {
        if (candles[i][0] > maxH) {
            maxH = candles[i][0];
        }
    }
    vector<vector<int>> bit(masks, vector<int>(maxH + 2, 0));
    auto bitQuery = [&](int mask, int h) {
        long long sum = 0;
        for (int i = h; i > 0; i -= i & -i) {
            sum += bit[mask][i];
        }
        return (int)(sum % MOD);
    };
    auto bitAdd = [&](int mask, int h, int val) {
        for (int i = h; i <= maxH + 1; i += i & -i) {
            bit[mask][i] += val;
            if (bit[mask][i] >= MOD) {
                bit[mask][i] -= MOD;
            }
        }
    };
    vector<int> q(masks, 0);
    for (int i = 0; i < (int)candles.size(); i++) {
        int h = candles[i][0];
        int cbit = 1 << (candles[i][1] - 1);
        for (int mask = 0; mask < masks; mask++) {
            q[mask] = bitQuery(mask, h - 1);
        }
        for (int mask = 0; mask < masks; mask++) {
            if (q[mask] != 0) {
                bitAdd(mask | cbit, h, q[mask]);
            }
        }
        bitAdd(cbit, h, 1);
    }
    return bitQuery(masks - 1, maxH + 1);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string nk_temp;
    getline(cin, nk_temp);

    vector<string> nk = split(rtrim(nk_temp));

    int n = stoi(nk[0]);

    int k = stoi(nk[1]);

    vector<vector<int>> candles(n);

    for (int i = 0; i < n; i++) {
        candles[i].resize(2);

        string candles_row_temp_temp;
        getline(cin, candles_row_temp_temp);

        vector<string> candles_row_temp = split(rtrim(candles_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int candles_row_item = stoi(candles_row_temp[j]);

            candles[i][j] = candles_row_item;
        }
    }

    int result = candlesCounting(k, candles);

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
