#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'quadrants' function below.
 *
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY p
 *  2. STRING_ARRAY queries
 */

void quadrants(vector<vector<int>> p, vector<string> queries) {
    int n = (int)p.size();
    vector<array<int, 4>> tree(4 * n + 4);
    vector<int> lazyX(4 * n + 4, 0);
    vector<int> lazyY(4 * n + 4, 0);
    function<void(int)> applyX = [&](int node) {
        swap(tree[node][0], tree[node][3]);
        swap(tree[node][1], tree[node][2]);
        lazyX[node] ^= 1;
    };
    function<void(int)> applyY = [&](int node) {
        swap(tree[node][0], tree[node][1]);
        swap(tree[node][2], tree[node][3]);
        lazyY[node] ^= 1;
    };
    function<void(int)> push = [&](int node) {
        if (lazyX[node]) {
            applyX(node * 2);
            applyX(node * 2 + 1);
            lazyX[node] = 0;
        }
        if (lazyY[node]) {
            applyY(node * 2);
            applyY(node * 2 + 1);
            lazyY[node] = 0;
        }
    };
    function<void(int, int, int)> build = [&](int node, int l, int r) {
        if (l == r) {
            tree[node] = {0, 0, 0, 0};
            int x = p[l][0];
            int y = p[l][1];
            int quad = 3;
            if (x > 0 && y > 0) {
                quad = 0;
            } else if (x < 0 && y > 0) {
                quad = 1;
            } else if (x < 0 && y < 0) {
                quad = 2;
            }
            tree[node][quad] = 1;
            return;
        }
        int mid = (l + r) / 2;
        build(node * 2, l, mid);
        build(node * 2 + 1, mid + 1, r);
        for (int k = 0; k < 4; k++) {
            tree[node][k] = tree[node * 2][k] + tree[node * 2 + 1][k];
        }
    };
    build(1, 0, n - 1);
    function<void(int, int, int, int, int, int)> update = [&](int node, int l, int r, int ql, int qr, int type) {
        if (qr < l || r < ql) {
            return;
        }
        if (ql <= l && r <= qr) {
            if (type == 0) {
                applyX(node);
            } else {
                applyY(node);
            }
            return;
        }
        push(node);
        int mid = (l + r) / 2;
        update(node * 2, l, mid, ql, qr, type);
        update(node * 2 + 1, mid + 1, r, ql, qr, type);
        for (int k = 0; k < 4; k++) {
            tree[node][k] = tree[node * 2][k] + tree[node * 2 + 1][k];
        }
    };
    function<void(int, int, int, int, int, array<int, 4>&)> query = [&](int node, int l, int r, int ql, int qr, array<int, 4>& res) {
        if (qr < l || r < ql) {
            return;
        }
        if (ql <= l && r <= qr) {
            for (int k = 0; k < 4; k++) {
                res[k] += tree[node][k];
            }
            return;
        }
        push(node);
        int mid = (l + r) / 2;
        query(node * 2, l, mid, ql, qr, res);
        query(node * 2 + 1, mid + 1, r, ql, qr, res);
    };
    string out;
    for (size_t qi = 0; qi < queries.size(); qi++) {
        stringstream ss(queries[qi]);
        char type;
        int i, j;
        ss >> type >> i >> j;
        i--;
        j--;
        if (type == 'X') {
            update(1, 0, n - 1, i, j, 0);
        } else if (type == 'Y') {
            update(1, 0, n - 1, i, j, 1);
        } else {
            array<int, 4> res = {0, 0, 0, 0};
            query(1, 0, n - 1, i, j, res);
            out += to_string(res[0]);
            out += " ";
            out += to_string(res[1]);
            out += " ";
            out += to_string(res[2]);
            out += " ";
            out += to_string(res[3]);
            out += "\n";
        }
    }
    cout << out;

}

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> p(n);

    for (int i = 0; i < n; i++) {
        p[i].resize(2);

        string p_row_temp_temp;
        getline(cin, p_row_temp_temp);

        vector<string> p_row_temp = split(rtrim(p_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int p_row_item = stoi(p_row_temp[j]);

            p[i][j] = p_row_item;
        }
    }

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    vector<string> queries(q);

    for (int i = 0; i < q; i++) {
        string queries_item;
        getline(cin, queries_item);

        queries[i] = queries_item;
    }

    quadrants(p, queries);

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
