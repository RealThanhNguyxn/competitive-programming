#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'largestValue' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts INTEGER_ARRAY A as parameter.
 */

long largestValue(vector<int> A) {
    // Return the largest value of any of A's nonempty subarrays.
    int n = (int)A.size();
    if (n == 0) {
        return 0;
    }
    vector<long long> pref(n + 1, 0);
    vector<long long> prefSq(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long v = A[i - 1];
        pref[i] = pref[i - 1] + v;
        prefSq[i] = prefSq[i - 1] + v * v;
    }
    vector<long long> xs = pref;
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    struct Line {
        long long m;
        long long b;
        bool empty;
        Line() {
            m = 0;
            b = 0;
            empty = true;
        }
        Line(long long m_, long long b_) {
            m = m_;
            b = b_;
            empty = false;
        }
        long long get(long long x) const {
            return m * x + b;
        }
    };
    struct LiChao {
        int n;
        vector<long long> xs;
        vector<Line> seg;
        LiChao() {
        }
        LiChao(const vector<long long>& xs_) {
            init(xs_);
        }
        void init(const vector<long long>& xs_) {
            xs = xs_;
            n = (int)xs.size();
            seg.assign(4 * n + 4, Line());
        }
        void addLine(Line newLine) {
            addLine(newLine, 1, 0, n - 1);
        }
        void addLine(Line newLine, int node, int l, int r) {
            int mid = (l + r) / 2;
            Line cur = seg[node];
            if (cur.empty) {
                seg[node] = newLine;
                return;
            }
            if (newLine.get(xs[mid]) > cur.get(xs[mid])) {
                swap(seg[node], newLine);
            }
            if (l == r) {
                return;
            }
            if (newLine.get(xs[l]) > seg[node].get(xs[l])) {
                addLine(newLine, node * 2, l, mid);
            } else if (newLine.get(xs[r]) > seg[node].get(xs[r])) {
                addLine(newLine, node * 2 + 1, mid + 1, r);
            }
        }
        long long query(long long x) {
            int idx = lower_bound(xs.begin(), xs.end(), x) - xs.begin();
            return query(idx, 1, 0, n - 1);
        }
        long long query(int idx, int node, int l, int r) {
            long long res = -4000000000000000000LL;
            if (!seg[node].empty) {
                res = seg[node].get(xs[idx]);
            }
            if (l == r) {
                return res;
            }
            int mid = (l + r) / 2;
            if (idx <= mid) {
                long long left = query(idx, node * 2, l, mid);
                if (left > res) {
                    res = left;
                }
            } else {
                long long right = query(idx, node * 2 + 1, mid + 1, r);
                if (right > res) {
                    res = right;
                }
            }
            return res;
        }
    };
    LiChao lichao(xs);
    long long best2 = -4000000000000000000LL;
    lichao.addLine(Line(-2LL * pref[0], pref[0] * pref[0] + prefSq[0]));
    for (int r = 1; r <= n; r++) {
        long long x = pref[r];
        long long bestLine = lichao.query(x);
        long long total2 = pref[r] * pref[r] - prefSq[r] + bestLine;
        if (total2 > best2) {
            best2 = total2;
        }
        lichao.addLine(Line(-2LL * pref[r], pref[r] * pref[r] + prefSq[r]));
    }
    long long answer = best2 / 2;
    return (long)answer;
}int main()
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

    long result = largestValue(A);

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
