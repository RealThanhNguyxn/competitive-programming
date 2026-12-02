#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
   * The function is expected to return an INTEGER.
   * The function accepts following parameters:
   *  1. INTEGER_ARRAY a
   *  2. INTEGER_ARRAY w
   */
  
  long long solve(vector<int> a, vector<int> w) {
    int n = (int)a.size();
    if (n == 0) {
        return 0;
    }
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<long long> bit(m + 2, 0);
    auto bitQuery = [&](int idx) -> long long {
        long long res = 0;
        for (int i = idx; i > 0; i -= i & (-i)) {
            if (bit[i] > res) {
                res = bit[i];
            }
        }
        return res;
    };
    auto bitUpdate = [&](int idx, long long val) {
        for (int i = idx; i <= m; i += i & (-i)) {
            if (val > bit[i]) {
                bit[i] = val;
            }
        }
    };
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        int idx = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
        long long best = bitQuery(idx - 1);
        long long cur = best + (long long)w[i];
        if (cur > ans) {
            ans = cur;
        }
        bitUpdate(idx, cur);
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
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        string a_temp_temp;
        getline(cin, a_temp_temp);

        vector<string> a_temp = split(rtrim(a_temp_temp));

        vector<int> a(n);

        for (int i = 0; i < n; i++) {
            int a_item = stoi(a_temp[i]);

            a[i] = a_item;
        }

        string w_temp_temp;
        getline(cin, w_temp_temp);

        vector<string> w_temp = split(rtrim(w_temp_temp));

        vector<int> w(n);

        for (int i = 0; i < n; i++) {
            int w_item = stoi(w_temp[i]);

            w[i] = w_item;
        }

        long long result = solve(a, w);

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
