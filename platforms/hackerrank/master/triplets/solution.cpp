#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts LONG_INTEGER_ARRAY d as parameter.
 */

long solve(vector<long> d) {
    int n = (int)d.size();
    vector<long> vals = d;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<int> firstPos(m, -1);
    vector<int> lastPos(m, -1);
    for (int i = 0; i < n; ++i) {
        int id = (int)(lower_bound(vals.begin(), vals.end(), d[i]) - vals.begin());
        if (firstPos[id] == -1) {
            firstPos[id] = i;
        }
        lastPos[id] = i;
    }
    struct BIT {
        int n;
        vector<int> bit;
        BIT(int n_) : n(n_), bit(n_ + 2, 0) {
        }
        void add(int idx, int delta) {
            for (int i = idx + 1; i <= n; i += i & -i) {
                bit[i] += delta;
            }
        }
        int sumPrefix(int idx) {
            int res = 0;
            for (int i = idx + 1; i > 0; i -= i & -i) {
                res += bit[i];
            }
            return res;
        }
        int countLess(int pos) {
            if (pos <= 0) {
                return 0;
            }
            return sumPrefix(pos - 1);
        }
        int countLessEq(int pos) {
            if (pos < 0) {
                return 0;
            }
            if (pos >= n) {
                pos = n - 1;
            }
            return sumPrefix(pos);
        }
    };
    vector<long long> left1(m, 0);
    vector<long long> left2(m, 0);
    vector<long long> right1(m, 0);
    vector<long long> right2(m, 0);
    BIT bitL(n);
    for (int i = 0; i < m; ++i) {
        left1[i] = bitL.countLess(firstPos[i]);
        left2[i] = bitL.countLess(lastPos[i]);
        bitL.add(firstPos[i], 1);
    }
    BIT bitR(n);
    long long added = 0;
    for (int i = m - 1; i >= 0; --i) {
        right1[i] = added - bitR.countLessEq(firstPos[i]);
        right2[i] = added - bitR.countLessEq(lastPos[i]);
        bitR.add(lastPos[i], 1);
        ++added;
    }
    long long ans = 0;
    for (int i = 0; i < m; ++i) {
        if (firstPos[i] == lastPos[i]) {
            ans += left1[i] * right1[i];
        } else {
            ans += left1[i] * (right1[i] - right2[i]) + left2[i] * right2[i];
        }
    }
    return (long)ans;
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

    string d_count_temp;
    getline(cin, d_count_temp);

    int d_count = stoi(ltrim(rtrim(d_count_temp)));

    string d_temp_temp;
    getline(cin, d_temp_temp);

    vector<string> d_temp = split(rtrim(d_temp_temp));

    vector<long> d(d_count);

    for (int i = 0; i < d_count; i++) {
        long d_item = stol(d_temp[i]);

        d[i] = d_item;
    }

    long result = solve(d);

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
