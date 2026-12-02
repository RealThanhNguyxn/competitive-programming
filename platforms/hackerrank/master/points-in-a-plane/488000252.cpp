#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'pointsInPlane' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts 2D_INTEGER_ARRAY coordinates as parameter.
 */

vector<int> pointsInPlane(vector<vector<int>> coordinates) {
    const int MOD = 1000000007;
    int n = (int)coordinates.size();
    vector<int> xs(n);
    vector<int> ys(n);
    for (int i = 0; i < n; i++) {
        xs[i] = coordinates[i][0];
        ys[i] = coordinates[i][1];
    }
    vector<vector<int>> lineMask(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                lineMask[i][j] = (1 << i);
                continue;
            }
            int m = 0;
            for (int k = 0; k < n; k++) {
                long long cross = (long long)(xs[j] - xs[i]) * (ys[k] - ys[i]) - (long long)(ys[j] - ys[i]) * (xs[k] - xs[i]);
                if (cross == 0) {
                    m |= (1 << k);
                }
            }
            lineMask[i][j] = m;
        }
    }
    int full = (1 << n) - 1;
    vector<char> collinear(full + 1, 0);
    collinear[0] = 1;
    for (int mask = 1; mask <= full; mask++) {
        int i = __builtin_ctz(mask);
        int rest = mask ^ (1 << i);
        if (rest == 0) {
            collinear[mask] = 1;
            continue;
        }
        int j = __builtin_ctz(rest);
        collinear[mask] = ((mask & ~lineMask[i][j]) == 0);
    }
    vector<int> turns(full + 1, 0);
    vector<int> ways(full + 1, 0);
    ways[0] = 1;
    for (int mask = 1; mask <= full; mask++) {
        int i = __builtin_ctz(mask);
        int rest = mask ^ (1 << i);
        int best = n + 1;
        long long cnt = 0;
        for (int sub = rest; ; sub = (sub - 1) & rest) {
            int s = sub | (1 << i);
            if (collinear[s]) {
                int cand = turns[mask ^ s] + 1;
                if (cand < best) {
                    best = cand;
                    cnt = ways[mask ^ s];
                } else if (cand == best) {
                    cnt += ways[mask ^ s];
                    if (cnt >= (1LL << 60)) {
                        cnt %= MOD;
                    }
                }
            }
            if (sub == 0) {
                break;
            }
        }
        turns[mask] = best;
        ways[mask] = (int)(cnt % MOD);
    }
    long long fact = 1;
    for (int t = 2; t <= turns[full]; t++) {
        fact = fact * t % MOD;
    }
    vector<int> ans;
    ans.push_back(turns[full]);
    ans.push_back((int)(ways[full] * fact % MOD));
    return ans;

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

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

        vector<int> result = pointsInPlane(coordinates);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << " ";
            }
        }

        fout << "\n";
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
