#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);
    vector<int> box(n);

    for (int i = 0; i < n; i++) {
        int box_item;
        cin >> box_item;
        box[i] = box_item;
    }

    cin.tie(nullptr);
    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        a[i] = box[i];
    }
    struct SegTree {
        int n;
        vector<long long> mn;
        vector<long long> mx;
        vector<long long> sum;
        vector<long long> add;
        vector<long long> setv;
        vector<char> hasSet;
        vector<long long> init;
        SegTree() {
        }
        SegTree(const vector<long long> &arr) {
            n = (int)arr.size();
            init = arr;
            mn.assign(4 * n + 4, 0);
            mx.assign(4 * n + 4, 0);
            sum.assign(4 * n + 4, 0);
            add.assign(4 * n + 4, 0);
            setv.assign(4 * n + 4, 0);
            hasSet.assign(4 * n + 4, 0);
            if (n > 0) {
                build(1, 0, n - 1);
            }
        }
        long long floorDiv(long long x, long long d) {
            if (x >= 0) {
                return x / d;
            }
            return - ((-x + d - 1) / d);
        }
        void build(int node, int l, int r) {
            if (l == r) {
                mn[node] = init[l];
                mx[node] = init[l];
                sum[node] = init[l];
                return;
            }
            int mid = (l + r) / 2;
            build(node * 2, l, mid);
            build(node * 2 + 1, mid + 1, r);
            pull(node);
        }
        void applySet(int node, int len, long long v) {
            mn[node] = v;
            mx[node] = v;
            sum[node] = v * len;
            hasSet[node] = 1;
            setv[node] = v;
            add[node] = 0;
        }
        void applyAdd(int node, int len, long long v) {
            mn[node] += v;
            mx[node] += v;
            sum[node] += v * len;
            add[node] += v;
        }
        void push(int node, int l, int r) {
            if (l == r) {
                hasSet[node] = 0;
                add[node] = 0;
                return;
            }
            int mid = (l + r) / 2;
            int leftLen = mid - l + 1;
            int rightLen = r - mid;
            if (hasSet[node]) {
                applySet(node * 2, leftLen, setv[node]);
                applySet(node * 2 + 1, rightLen, setv[node]);
                hasSet[node] = 0;
            }
            if (add[node] != 0) {
                applyAdd(node * 2, leftLen, add[node]);
                applyAdd(node * 2 + 1, rightLen, add[node]);
                add[node] = 0;
            }
        }
        void pull(int node) {
            mn[node] = min(mn[node * 2], mn[node * 2 + 1]);
            mx[node] = max(mx[node * 2], mx[node * 2 + 1]);
            sum[node] = sum[node * 2] + sum[node * 2 + 1];
        }
        void rangeAdd(int node, int l, int r, int ql, int qr, long long v) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                applyAdd(node, r - l + 1, v);
                return;
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            rangeAdd(node * 2, l, mid, ql, qr, v);
            rangeAdd(node * 2 + 1, mid + 1, r, ql, qr, v);
            pull(node);
        }
        void rangeAdd(int l, int r, long long v) {
            if (l > r || n == 0) {
                return;
            }
            rangeAdd(1, 0, n - 1, l, r, v);
        }
        void rangeDivide(int node, int l, int r, int ql, int qr, long long d) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                long long curMn = mn[node];
                long long curMx = mx[node];
                if (curMx - curMn <= 1) {
                    long long newMn = floorDiv(curMn, d);
                    long long newMx = floorDiv(curMx, d);
                    if (newMn == newMx) {
                        applySet(node, r - l + 1, newMn);
                    } else {
                        applyAdd(node, r - l + 1, newMn - curMn);
                    }
                    return;
                }
                long long fMn = floorDiv(curMn, d);
                long long fMx = floorDiv(curMx, d);
                if (fMn == fMx) {
                    applySet(node, r - l + 1, fMn);
                    return;
                }
                if (l == r) {
                    applySet(node, 1, fMn);
                    return;
                }
                push(node, l, r);
                int mid = (l + r) / 2;
                rangeDivide(node * 2, l, mid, ql, qr, d);
                rangeDivide(node * 2 + 1, mid + 1, r, ql, qr, d);
                pull(node);
                return;
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            rangeDivide(node * 2, l, mid, ql, qr, d);
            rangeDivide(node * 2 + 1, mid + 1, r, ql, qr, d);
            pull(node);
        }
        void rangeDivide(int l, int r, long long d) {
            if (l > r || n == 0) {
                return;
            }
            rangeDivide(1, 0, n - 1, l, r, d);
        }
        long long queryMin(int node, int l, int r, int ql, int qr) {
            if (ql <= l && r <= qr) {
                return mn[node];
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            long long res = 4000000000000000000LL;
            if (ql <= mid) {
                res = min(res, queryMin(node * 2, l, mid, ql, qr));
            }
            if (qr > mid) {
                res = min(res, queryMin(node * 2 + 1, mid + 1, r, ql, qr));
            }
            return res;
        }
        long long queryMin(int l, int r) {
            return queryMin(1, 0, n - 1, l, r);
        }
        long long querySum(int node, int l, int r, int ql, int qr) {
            if (ql <= l && r <= qr) {
                return sum[node];
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            long long res = 0;
            if (ql <= mid) {
                res += querySum(node * 2, l, mid, ql, qr);
            }
            if (qr > mid) {
                res += querySum(node * 2 + 1, mid + 1, r, ql, qr);
            }
            return res;
        }
        long long querySum(int l, int r) {
            return querySum(1, 0, n - 1, l, r);
        }
    };
    SegTree st(a);
    string out;
    out.reserve(1024);
    for (int i = 0; i < q; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            int l;
            int r;
            long long c;
            cin >> l >> r >> c;
            st.rangeAdd(l, r, c);
        } else if (type == 2) {
            int l;
            int r;
            long long d;
            cin >> l >> r >> d;
            st.rangeDivide(l, r, d);
        } else if (type == 3) {
            int l;
            int r;
            cin >> l >> r;
            long long ans = st.queryMin(l, r);
            out += to_string(ans);
            out.push_back('\n');
        } else if (type == 4) {
            int l;
            int r;
            cin >> l >> r;
            long long ans = st.querySum(l, r);
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    cout << out;

    return 0;
}

string ltrim(const string &str) {    string s(str);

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
