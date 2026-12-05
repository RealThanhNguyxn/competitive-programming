#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'taskScheduling' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER d
 *  2. INTEGER m
 */

int taskScheduling(int d, int m) {
    const int MAXD = 100000;
    static vector<long long> mx;
    static vector<long long> lz;
    static bool built = false;
    function<void(int, int, int)> build = [&](int node, int l, int r) {
        if (l == r) {
            mx[node] = -l;
            return;
        }
        int mid = (l + r) / 2;
        build(node * 2, l, mid);
        build(node * 2 + 1, mid + 1, r);
        mx[node] = max(mx[node * 2], mx[node * 2 + 1]);
    };
    function<void(int, int, int, int, int, long long)> update = [&](int node, int l, int r, int ql, int qr, long long val) {
        if (qr < l || r < ql) {
            return;
        }
        if (ql <= l && r <= qr) {
            mx[node] += val;
            lz[node] += val;
            return;
        }
        int mid = (l + r) / 2;
        if (lz[node] != 0) {
            mx[node * 2] += lz[node];
            lz[node * 2] += lz[node];
            mx[node * 2 + 1] += lz[node];
            lz[node * 2 + 1] += lz[node];
            lz[node] = 0;
        }
        update(node * 2, l, mid, ql, qr, val);
        update(node * 2 + 1, mid + 1, r, ql, qr, val);
        mx[node] = max(mx[node * 2], mx[node * 2 + 1]);
    };
    if (!built) {
        mx.assign(4 * MAXD + 4, 0);
        lz.assign(4 * MAXD + 4, 0);
        build(1, 1, MAXD);
        built = true;
    }
    if (d < 1) {
        d = 1;
    }
    if (d <= MAXD) {
        update(1, 1, MAXD, d, MAXD, m);
    }
    long long best = mx[1];
    if (best < 0) {
        best = 0;
    }
    return (int)best;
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

        int d = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        int result = taskScheduling(d, m);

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
