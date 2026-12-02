#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY a
 *  2. 2D_INTEGER_ARRAY queries
 */

vector<long long> solve(vector<int> a, vector<vector<int>> queries) {
    struct Treap {
        struct Node {
            long long val;
            long long sum;
            int pr;
            int l;
            int r;
            int sz;
            Node() : val(0), sum(0), pr(0), l(0), r(0), sz(0) {
            }
            Node(long long v, int p) : val(v), sum(v), pr(p), l(0), r(0), sz(1) {
            }
        };
        vector<Node> t;
        unsigned long long rngState;
        Treap() : rngState(88172645463325252ULL) {
            t.reserve(200005);
            t.push_back(Node());
        }
        int nextPriority() {
            rngState ^= rngState << 13;
            rngState ^= rngState >> 7;
            rngState ^= rngState << 17;
            return (int)(rngState >> 32);
        }
        int newNode(long long v) {
            t.push_back(Node(v, nextPriority()));
            return (int)t.size() - 1;
        }
        int getSize(int v) {
            return v ? t[v].sz : 0;
        }
        long long getSum(int v) {
            return v ? t[v].sum : 0;
        }
        void upd(int v) {
            if (v) {
                t[v].sz = 1 + getSize(t[v].l) + getSize(t[v].r);
                t[v].sum = t[v].val + getSum(t[v].l) + getSum(t[v].r);
            }
        }
        void split(int v, int k, int& l, int& r) {
            if (!v) {
                l = 0;
                r = 0;
                return;
            }
            if (getSize(t[v].l) >= k) {
                split(t[v].l, k, l, t[v].l);
                r = v;
                upd(r);
            } else {
                split(t[v].r, k - getSize(t[v].l) - 1, t[v].r, r);
                l = v;
                upd(l);
            }
        }
        int merge(int l, int r) {
            if (!l) {
                return r;
            }
            if (!r) {
                return l;
            }
            if (t[l].pr < t[r].pr) {
                t[l].r = merge(t[l].r, r);
                upd(l);
                return l;
            } else {
                t[r].l = merge(l, t[r].l);
                upd(r);
                return r;
            }
        }
    };
    int n = (int)a.size();
    Treap tr;
    int bRoot = 0;
    int cRoot = 0;
    for (int i = 0; i < n; ++i) {
        int node = tr.newNode(a[i]);
        if (i % 2 == 0) {
            bRoot = tr.merge(bRoot, node);
        } else {
            cRoot = tr.merge(cRoot, node);
        }
    }
    vector<long long> ans;
    for (int qi = 0; qi < (int)queries.size(); ++qi) {
        int tp = queries[qi][0];
        int l = queries[qi][1];
        int r = queries[qi][2];
        if (tp == 1) {
            if (l % 2 == 1) {
                int k = (l + 1) / 2;
                int m = r / 2;
                int len = m - k + 1;
                int b1;
                int b2;
                int b3;
                int c1;
                int c2;
                int c3;
                int tmp;
                tr.split(bRoot, k - 1, b1, tmp);
                tr.split(tmp, len, b2, b3);
                tr.split(cRoot, k - 1, c1, tmp);
                tr.split(tmp, len, c2, c3);
                bRoot = tr.merge(b1, tr.merge(c2, b3));
                cRoot = tr.merge(c1, tr.merge(b2, c3));
            } else {
                int k = l / 2;
                int m = (r + 1) / 2;
                int len = m - k;
                int b1;
                int b2;
                int b3;
                int c1;
                int c2;
                int c3;
                int tmp;
                tr.split(bRoot, k, b1, tmp);
                tr.split(tmp, len, b2, b3);
                tr.split(cRoot, k - 1, c1, tmp);
                tr.split(tmp, len, c2, c3);
                bRoot = tr.merge(b1, tr.merge(c2, b3));
                cRoot = tr.merge(c1, tr.merge(b2, c3));
            }
        } else {
            long long sum = 0;
            int firstOdd = (l % 2 == 1) ? l : l + 1;
            int lastOdd = (r % 2 == 1) ? r : r - 1;
            if (firstOdd <= lastOdd) {
                int jLow = (firstOdd + 1) / 2;
                int jHigh = (lastOdd + 1) / 2;
                int len = jHigh - jLow + 1;
                int b1;
                int b2;
                int b3;
                int tmp;
                tr.split(bRoot, jLow - 1, b1, tmp);
                tr.split(tmp, len, b2, b3);
                sum += tr.getSum(b2);
                bRoot = tr.merge(b1, tr.merge(b2, b3));
            }
            int firstEven = (l % 2 == 0) ? l : l + 1;
            int lastEven = (r % 2 == 0) ? r : r - 1;
            if (firstEven <= lastEven) {
                int jLow = firstEven / 2;
                int jHigh = lastEven / 2;
                int len = jHigh - jLow + 1;
                int c1;
                int c2;
                int c3;
                int tmp;
                tr.split(cRoot, jLow - 1, c1, tmp);
                tr.split(tmp, len, c2, c3);
                sum += tr.getSum(c2);
                cRoot = tr.merge(c1, tr.merge(c2, c3));
            }
            ans.push_back(sum);
        }
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);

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
        queries[i].resize(3);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<long long> result = solve(a, queries);

    for (size_t i = 0; i < result.size(); i++) {        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }

    fout << "\n";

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
