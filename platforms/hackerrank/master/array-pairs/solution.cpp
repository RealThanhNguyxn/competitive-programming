#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
   * The function is expected to return a LONG_INTEGER.
   * The function accepts INTEGER_ARRAY arr as parameter.
   */
  
  long solve(vector<int> arr) {
    int n = (int)arr.size();
    if (n < 2) {
        return 0;
    }
    vector<int> lg(n + 1);
    lg[1] = 0;
    for (int i = 2; i <= n; i++) {
        lg[i] = lg[i / 2] + 1;
    }
    int LOGV = lg[n] + 1;
    vector<vector<int>> st(LOGV, vector<int>(n));
    for (int i = 0; i < n; i++) {
        st[0][i] = i;
    }
    for (int k = 1; k < LOGV; k++) {
        for (int i = 0; i + (1 << k) <= n; i++) {
            int i1 = st[k - 1][i];
            int i2 = st[k - 1][i + (1 << (k - 1))];
            st[k][i] = (arr[i1] >= arr[i2]) ? i1 : i2;
        }
    }
    auto queryMax = [&](int l, int r) -> int {
        int k = lg[r - l + 1];
        int i1 = st[k][l];
        int i2 = st[k][r - (1 << k) + 1];
        return (arr[i1] >= arr[i2]) ? i1 : i2;
    };
    struct Query {
        int l;
        int r;
        int K;
    };
    vector<Query> queries;
    vector<int> stackL;
    vector<int> stackR;
    stackL.push_back(0);
    stackR.push_back(n - 1);
    while (!stackL.empty()) {
        int l = stackL.back();
        int r = stackR.back();
        stackL.pop_back();
        stackR.pop_back();
        if (l >= r) {
            continue;
        }
        int m = queryMax(l, r);
        int M = arr[m];
        int leftSize = m - l;
        int rightSize = r - m;
        int xSize = leftSize + 1;
        int ySize = rightSize + 1;
        if (xSize <= ySize) {
            for (int pos = l; pos <= m; pos++) {
                int K = M / arr[pos];
                int ql = (pos == m) ? (m + 1) : m;
                int qr = r;
                if (ql <= qr) {
                    Query qq;
                    qq.l = ql;
                    qq.r = qr;
                    qq.K = K;
                    queries.push_back(qq);
                }
            }
        } else {
            for (int pos = m; pos <= r; pos++) {
                int K = M / arr[pos];
                int ql = l;
                int qr = (pos == m) ? (m - 1) : m;
                if (ql <= qr) {
                    Query qq;
                    qq.l = ql;
                    qq.r = qr;
                    qq.K = K;
                    queries.push_back(qq);
                }
            }
        }
        if (l <= m - 1) {
            stackL.push_back(l);
            stackR.push_back(m - 1);
        }
        if (m + 1 <= r) {
            stackL.push_back(m + 1);
            stackR.push_back(r);
        }
    }
    vector<int> posByValue(n);
    for (int i = 0; i < n; i++) {
        posByValue[i] = i;
    }
    sort(posByValue.begin(), posByValue.end(), [&](int i, int j) {
        return arr[i] < arr[j];
    });
    sort(queries.begin(), queries.end(), [&](const Query &a, const Query &b) {
        return a.K < b.K;
    });
    vector<int> bit(n + 2, 0);
    auto bitAdd = [&](int idx) {
        for (int i = idx + 1; i <= n; i += i & (-i)) {
            bit[i]++;
        }
    };
    auto bitPrefix = [&](int idx) -> int {
        int res = 0;
        for (int i = idx + 1; i > 0; i -= i & (-i)) {
            res += bit[i];
        }
        return res;
    };
    long long total = 0;
    int ptr = 0;
    for (int i = 0; i < (int)queries.size(); i++) {
        while (ptr < n && arr[posByValue[ptr]] <= queries[i].K) {
            bitAdd(posByValue[ptr]);
            ptr++;
        }
        int cnt = bitPrefix(queries[i].r);
        if (queries[i].l > 0) {
            cnt -= bitPrefix(queries[i].l - 1);
        }
        total += cnt;
    }
    return (long)total;
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

    string arr_count_temp;
    getline(cin, arr_count_temp);

    int arr_count = stoi(ltrim(rtrim(arr_count_temp)));

    string arr_temp_temp;
    getline(cin, arr_temp_temp);

    vector<string> arr_temp = split(rtrim(arr_temp_temp));

    vector<int> arr(arr_count);

    for (int i = 0; i < arr_count; i++) {
        int arr_item = stoi(arr_temp[i]);

        arr[i] = arr_item;
    }

    long result = solve(arr);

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
