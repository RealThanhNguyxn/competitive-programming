#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'sortedSubsegments' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY a
 *  3. 2D_INTEGER_ARRAY queries
 */

int sortedSubsegments(int k, vector<int> a, vector<vector<int>> queries) {
    int n = a.size();
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    struct SegTree {
        int n;
        vector<int> sum;
        vector<int> lazy;
        SegTree(const vector<int> &arr) {
            n = arr.size();
            sum.assign(4 * n, 0);
            lazy.assign(4 * n, -1);
            build(1, 0, n - 1, arr);
        }
        void build(int node, int l, int r, const vector<int> &arr) {
            if (l == r) {
                sum[node] = arr[l];
                return;
            }
            int mid = (l + r) / 2;
            build(node * 2, l, mid, arr);
            build(node * 2 + 1, mid + 1, r, arr);
            sum[node] = sum[node * 2] + sum[node * 2 + 1];
        }
        void apply(int node, int l, int r, int val) {
            sum[node] = val * (r - l + 1);
            lazy[node] = val;
        }
        void push(int node, int l, int r) {
            if (lazy[node] != -1 && l != r) {
                int mid = (l + r) / 2;
                apply(node * 2, l, mid, lazy[node]);
                apply(node * 2 + 1, mid + 1, r, lazy[node]);
            }
            lazy[node] = -1;
        }
        void update(int node, int l, int r, int ql, int qr, int val) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                apply(node, l, r, val);
                return;
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            update(node * 2, l, mid, ql, qr, val);
            update(node * 2 + 1, mid + 1, r, ql, qr, val);
            sum[node] = sum[node * 2] + sum[node * 2 + 1];
        }
        int query(int node, int l, int r, int ql, int qr) {
            if (qr < l || r < ql) {
                return 0;
            }
            if (ql <= l && r <= qr) {
                return sum[node];
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            return query(node * 2, l, mid, ql, qr) + query(node * 2 + 1, mid + 1, r, ql, qr);
        }
    };
    int lo = 0;
    int hi = (int)vals.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        int x = vals[mid];
        vector<int> b(n);
        for (int i = 0; i < n; i++) {
            b[i] = (a[i] <= x) ? 1 : 0;
        }
        SegTree st(b);
        for (auto &qq : queries) {
            int l = qq[0];
            int r = qq[1];
            int cnt = st.query(1, 0, n - 1, l, r);
            if (cnt > 0) {
                st.update(1, 0, n - 1, l, l + cnt - 1, 1);
            }
            if (l + cnt <= r) {
                st.update(1, 0, n - 1, l + cnt, r, 0);
            }
        }
        int bk = st.query(1, 0, n - 1, k, k);
        if (bk == 1) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return vals[lo];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);

    int k = stoi(first_multiple_input[2]);

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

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

    int result = sortedSubsegments(k, a, queries);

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
