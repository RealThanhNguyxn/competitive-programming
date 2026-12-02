#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
   * The function is expected to return an INTEGER.
   * The function accepts 2D_INTEGER_ARRAY tree as parameter.
   */
  
  long long solve(vector<vector<int>> tree) {
    int n = (int)tree.size() + 1;
    if (n <= 0) {
        return 0;
    }
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < (int)tree.size(); i++) {
        if (tree[i].size() >= 2) {
            int u = tree[i][0];
            int v = tree[i][1];
            if (u >= 1 && u <= n && v >= 1 && v <= n) {
                adj[u].push_back(v);
                adj[v].push_back(u);
            }
        }
    }
    struct SegTree {
        int n;
        vector<int> mx;
        vector<int> cnt;
        vector<int> lazy;
        SegTree() {
            n = 0;
        }
        void init(int n_) {
            n = n_;
            mx.assign(4 * n + 4, 0);
            cnt.assign(4 * n + 4, 0);
            lazy.assign(4 * n + 4, 0);
            build(1, 1, n);
        }
        void build(int node, int l, int r) {
            if (l == r) {
                mx[node] = -1000000000;
                cnt[node] = 1;
                return;
            }
            int mid = (l + r) / 2;
            build(node * 2, l, mid);
            build(node * 2 + 1, mid + 1, r);
            pull(node);
        }
        void pull(int node) {
            mx[node] = max(mx[node * 2], mx[node * 2 + 1]);
            cnt[node] = 0;
            if (mx[node * 2] == mx[node]) {
                cnt[node] += cnt[node * 2];
            }
            if (mx[node * 2 + 1] == mx[node]) {
                cnt[node] += cnt[node * 2 + 1];
            }
        }
        void apply(int node, int v) {
            mx[node] += v;
            lazy[node] += v;
        }
        void push(int node, int l, int r) {
            if (lazy[node] != 0 && l != r) {
                apply(node * 2, lazy[node]);
                apply(node * 2 + 1, lazy[node]);
            }
            lazy[node] = 0;
        }
        void rangeAdd(int node, int l, int r, int ql, int qr, int v) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                apply(node, v);
                return;
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            rangeAdd(node * 2, l, mid, ql, qr, v);
            rangeAdd(node * 2 + 1, mid + 1, r, ql, qr, v);
            pull(node);
        }
        void rangeAdd(int l, int r, int v) {
            if (l > r || v == 0) {
                return;
            }
            rangeAdd(1, 1, n, l, r, v);
        }
        void pointSet(int node, int l, int r, int idx, int val) {
            if (l == r) {
                mx[node] = val;
                cnt[node] = 1;
                lazy[node] = 0;
                return;
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            if (idx <= mid) {
                pointSet(node * 2, l, mid, idx, val);
            } else {
                pointSet(node * 2 + 1, mid + 1, r, idx, val);
            }
            pull(node);
        }
        void pointSet(int idx, int val) {
            pointSet(1, 1, n, idx, val);
        }
        int rootCount() {
            return cnt[1];
        }
    };
    SegTree seg;
    seg.init(n);
    long long ans = 0;
    vector<int> neigh;
    for (int R = 1; R <= n; R++) {
        seg.pointSet(R, 0);
        neigh.clear();
        for (int i = 0; i < (int)adj[R].size(); i++) {
            int nb = adj[R][i];
            if (nb < R) {
                neigh.push_back(nb);
            }
        }
        sort(neigh.begin(), neigh.end());
        int k = (int)neigh.size();
        if (R > 1) {
            if (k == 0) {
                seg.rangeAdd(1, R - 1, -1);
            } else {
                int prev = 1;
                for (int i = 0; i < k; i++) {
                    int u = neigh[i];
                    int delta = (k - 1) - i;
                    if (prev <= u) {
                        seg.rangeAdd(prev, u, delta);
                    }
                    prev = u + 1;
                }
                if (prev <= R - 1) {
                    seg.rangeAdd(prev, R - 1, -1);
                }
            }
        }
        ans += seg.rootCount();
    }
    return ans;
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> tree(n - 1);

    for (int i = 0; i < n - 1; i++) {
        tree[i].resize(2);

        string tree_row_temp_temp;
        getline(cin, tree_row_temp_temp);

        vector<string> tree_row_temp = split(rtrim(tree_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int tree_row_item = stoi(tree_row_temp[j]);

            tree[i][j] = tree_row_item;
        }
    }

    long long result = solve(tree);

    fout << result << "\n";

    fout.close();    return 0;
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
