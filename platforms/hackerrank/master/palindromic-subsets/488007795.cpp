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
    string s;
    getline(cin, s);

    const long long MOD = 1000000007LL;
    vector<long long> pow2(n + 1);
    pow2[0] = 1;
    for (int i = 1; i <= n; i++) {
        pow2[i] = (pow2[i - 1] * 2) % MOD;
    }
    int SZ = 4 * max(1, n) + 5;
    vector<array<int, 26>> seg(SZ);
    vector<int> lazy(SZ, 0);
    for (int i = 0; i < SZ; i++) {
        seg[i].fill(0);
    }
    function<void(int, int, int)> build;
    build = [&](int node, int l, int r) {
        if (l == r) {
            seg[node][s[l] - 'a'] = 1;
            return;
        }
        int mid = (l + r) / 2;
        build(node * 2, l, mid);
        build(node * 2 + 1, mid + 1, r);
        for (int c = 0; c < 26; c++) {
            seg[node][c] = seg[node * 2][c] + seg[node * 2 + 1][c];
        }
    };
    if (n > 0) {
        build(1, 0, n - 1);
    }
    function<void(int, int)> applyShift = [&](int node, int shift) {
        shift = shift % 26;
        if (shift == 0) {
            return;
        }
        array<int, 26> old = seg[node];
        for (int c = 0; c < 26; c++) {
            seg[node][(c + shift) % 26] = old[c];
        }
        lazy[node] = (lazy[node] + shift) % 26;
    };
    function<void(int)> push = [&](int node) {
        if (lazy[node] != 0) {
            applyShift(node * 2, lazy[node]);
            applyShift(node * 2 + 1, lazy[node]);
            lazy[node] = 0;
        }
    };
    function<void(int, int, int, int, int, int)> update;
    update = [&](int node, int l, int r, int ql, int qr, int shift) {
        if (qr < l || r < ql) {
            return;
        }
        if (ql <= l && r <= qr) {
            applyShift(node, shift);
            return;
        }
        push(node);
        int mid = (l + r) / 2;
        update(node * 2, l, mid, ql, qr, shift);
        update(node * 2 + 1, mid + 1, r, ql, qr, shift);
        for (int c = 0; c < 26; c++) {
            seg[node][c] = seg[node * 2][c] + seg[node * 2 + 1][c];
        }
    };
    function<void(int, int, int, int, int, array<int, 26> &)> query;
    query = [&](int node, int l, int r, int ql, int qr, array<int, 26> &res) {
        if (qr < l || r < ql) {
            return;
        }
        if (ql <= l && r <= qr) {
            for (int c = 0; c < 26; c++) {
                res[c] += seg[node][c];
            }
            return;
        }
        push(node);
        int mid = (l + r) / 2;
        query(node * 2, l, mid, ql, qr, res);
        query(node * 2 + 1, mid + 1, r, ql, qr, res);
    };

    for (int q_itr = 0; q_itr < q; q_itr++) {
        int type;
        int i;
        int j;
        cin >> type >> i >> j;
        if (type == 1) {
            long long t;
            cin >> t;
            int shift = (int)(t % 26);
            if (shift != 0 && n > 0) {
                update(1, 0, n - 1, i, j, shift);
            }
        } else {
            array<int, 26> res;
            res.fill(0);
            if (n > 0) {
                query(1, 0, n - 1, i, j, res);
            }
            int m = 0;
            for (int c = 0; c < 26; c++) {
                if (res[c] > 0) {
                    m++;
                }
            }
            int len = j - i + 1;
            long long ans = (long long)(m + 1) * pow2[len - m] % MOD;
            ans = (ans - 1 + MOD) % MOD;
            cout << ans << "\n";
        }
    }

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
