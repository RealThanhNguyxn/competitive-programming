#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'arrayAndQueries' function below.
 *
   * The function is expected to return an INTEGER.
   * The function accepts following parameters:
   *  1. INTEGER_ARRAY A
   *  2. 2D_INTEGER_ARRAY queries
   */
  
  int arrayAndQueries(vector<int> A, vector<vector<int>> queries) {
    const long long MOD = 1000000007LL;
    unordered_map<int, int> freq;
    freq.reserve(A.size() + queries.size() * 2);
    for (int i = 0; i < (int)A.size(); i++) {
        freq[A[i]]++;
    }
    auto getFreq = [&](int v) -> int {
        auto it = freq.find(v);
        if (it == freq.end()) {
            return 0;
        }
        return it->second;
    };
    long long curF = 0;
    for (auto &p : freq) {
        int v = p.first;
        int fv = p.second;
        int fvm1 = getFreq(v - 1);
        if (fv > fvm1) {
            curF += fv - fvm1;
        }
    }
    auto applyDelta = [&](int x, int delta) {
        int fx = getFreq(x);
        int fxm1 = getFreq(x - 1);
        int fxp1 = getFreq(x + 1);
        long long before = 0;
        if (fx > fxm1) {
            before += fx - fxm1;
        }
        if (fxp1 > fx) {
            before += fxp1 - fx;
        }
        fx += delta;
        freq[x] = fx;
        long long after = 0;
        if (fx > fxm1) {
            after += fx - fxm1;
        }
        if (fxp1 > fx) {
            after += fxp1 - fx;
        }
        curF += after - before;
    };
    long long total = 0;
    for (int i = 0; i < (int)queries.size(); i++) {
        int id = queries[i][0];
        int val = queries[i][1];
        int idx = id - 1;
        int old = A[idx];
        if (old != val) {
            applyDelta(old, -1);
            applyDelta(val, 1);
            A[idx] = val;
        }
        long long term = (long long)(i + 1) * (curF % MOD) % MOD;
        total += term;
        if (total >= MOD) {
            total -= MOD;
        }
    }
    return (int)total;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string A_temp_temp;
    getline(cin, A_temp_temp);

    vector<string> A_temp = split(rtrim(A_temp_temp));

    vector<int> A(n);

    for (int i = 0; i < n; i++) {
        int A_item = stoi(A_temp[i]);

        A[i] = A_item;
    }

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(2);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    int result = arrayAndQueries(A, queries);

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
