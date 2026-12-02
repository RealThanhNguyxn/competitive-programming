#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'xorKey' function below.
 *
 * The function is expected to return a LONG_INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. LONG_INTEGER_ARRAY x
 *  2. 2D_LONG_INTEGER_ARRAY queries
 */

vector<long> xorKey(vector<long> x, vector<vector<long>> queries) {
    int n = (int)x.size();
    const int MAXB = 15;
    vector<array<int, 2>> child;
    vector<int> cnt;
    child.reserve((n + 5) * 20);
    cnt.reserve((n + 5) * 20);
    array<int, 2> zeroChild;
    zeroChild[0] = 0;
    zeroChild[1] = 0;
    child.push_back(zeroChild);
    cnt.push_back(0);
    vector<int> roots(n + 1, 0);
    roots[0] = 0;
    for (int i = 0; i < n; i++) {
        int prev = roots[i];
        int cur = (int)child.size();
        child.push_back(child[prev]);
        cnt.push_back(cnt[prev] + 1);
        roots[i + 1] = cur;
        int val = (int)x[i];
        for (int b = MAXB; b >= 0; b--) {
            int bit = (val >> b) & 1;
            int prevChild = child[prev][bit];
            int newChild = (int)child.size();
            child.push_back(child[prevChild]);
            cnt.push_back(cnt[prevChild] + 1);
            child[cur][bit] = newChild;
            cur = newChild;
            prev = prevChild;
        }
    }
    vector<long> ans;
    ans.reserve(queries.size());
    for (int qi = 0; qi < (int)queries.size(); qi++) {
        long a = queries[qi][0];
        int l = (int)queries[qi][1];
        int r = (int)queries[qi][2];
        if (l > r) {
            int tmp = l;
            l = r;
            r = tmp;
        }
        l--;
        r--;
        if (l < 0) {
            l = 0;
        }
        if (r >= n) {
            r = n - 1;
        }
        int nodeR = roots[r + 1];
        int nodeL = roots[l];
        long res = 0;
        int aval = (int)a;
        for (int b = MAXB; b >= 0; b--) {
            int bit = (aval >> b) & 1;
            int want = bit ^ 1;
            int childR = child[nodeR][want];
            int childL = child[nodeL][want];
            int have = cnt[childR] - cnt[childL];
            if (have > 0) {
                res |= (1L << b);
                nodeR = childR;
                nodeL = childL;
            } else {
                nodeR = child[nodeR][bit];
                nodeL = child[nodeL][bit];
            }
        }
        ans.push_back(res);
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

        int q = stoi(first_multiple_input[1]);

        string x_temp_temp;
        getline(cin, x_temp_temp);

        vector<string> x_temp = split(rtrim(x_temp_temp));

        vector<long> x(n);

        for (int i = 0; i < n; i++) {
            long x_item = stol(x_temp[i]);

            x[i] = x_item;
        }

        vector<vector<long>> queries(q);

        for (int i = 0; i < q; i++) {
            queries[i].resize(3);

            string queries_row_temp_temp;
            getline(cin, queries_row_temp_temp);

            vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

            for (int j = 0; j < 3; j++) {
                long queries_row_item = stol(queries_row_temp[j]);

                queries[i][j] = queries_row_item;
            }
        }

        vector<long> result = xorKey(x, queries);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << "\n";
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
