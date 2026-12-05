#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'minimumZooNumbers' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER m
 *  2. INTEGER n
 *  3. CHARACTER_ARRAY t
 *  4. INTEGER_ARRAY s
 *  5. INTEGER_ARRAY d
 */

vector<int> minimumZooNumbers(int m, int n, vector<char> t, vector<int> s, vector<int> d) {
    struct SegTree {
        int n;
        vector<int> mx;
        vector<int> lz;
        SegTree() {
        }
        SegTree(int n_) {
            init(n_);
        }
        void init(int n_) {
            n = n_;
            mx.assign(4 * n + 4, -1000000000);
            lz.assign(4 * n + 4, 0);
        }
        void push(int node) {
            if (lz[node] != 0) {
                for (int child = node * 2; child <= node * 2 + 1; child++) {
                    mx[child] += lz[node];
                    lz[child] += lz[node];
                }
                lz[node] = 0;
            }
        }
        void pointSet(int node, int l, int r, int pos, int val) {
            if (l == r) {
                mx[node] = val;
                lz[node] = 0;
                return;
            }
            push(node);
            int mid = (l + r) / 2;
            if (pos <= mid) {
                pointSet(node * 2, l, mid, pos, val);
            } else {
                pointSet(node * 2 + 1, mid + 1, r, pos, val);
            }
            mx[node] = max(mx[node * 2], mx[node * 2 + 1]);
        }
        void pointSet(int pos, int val) {
            pointSet(1, 1, n, pos, val);
        }
        void rangeAdd(int node, int l, int r, int ql, int qr, int val) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                mx[node] += val;
                lz[node] += val;
                return;
            }
            push(node);
            int mid = (l + r) / 2;
            rangeAdd(node * 2, l, mid, ql, qr, val);
            rangeAdd(node * 2 + 1, mid + 1, r, ql, qr, val);
            mx[node] = max(mx[node * 2], mx[node * 2 + 1]);
        }
        void rangeAdd(int l, int r, int val) {
            if (l > r) {
                return;
            }
            rangeAdd(1, 1, n, l, r, val);
        }
        int queryMax() {
            return mx[1];
        }
    };
    vector<vector<int>> atDestEC(m + 2);
    vector<vector<int>> atDestDM(m + 2);
    for (int i = 0; i < n; i++) {
        if (s[i] >= d[i]) {
            continue;
        }
        if (t[i] == 'E' || t[i] == 'C') {
            atDestEC[d[i]].push_back(s[i]);
        } else {
            atDestDM[d[i]].push_back(s[i]);
        }
    }
    vector<int> F(m + 1, 0);
    SegTree segEC(m);
    SegTree segDM(m);
    for (int z = 2; z <= m; z++) {
        segEC.pointSet(z - 1, F[z - 1]);
        segDM.pointSet(z - 1, F[z - 1]);
        for (size_t j = 0; j < atDestEC[z].size(); j++) {
            segEC.rangeAdd(1, atDestEC[z][j], 1);
        }
        for (size_t j = 0; j < atDestDM[z].size(); j++) {
            segDM.rangeAdd(1, atDestDM[z][j], 1);
        }
        F[z] = max(segEC.queryMax(), segDM.queryMax());
    }
    vector<int> ans(n, -1);
    int ptr = 1;
    for (int x = 1; x <= n; x++) {
        while (ptr <= m && F[ptr] < x) {
            ptr++;
        }
        if (ptr <= m) {
            ans[x - 1] = ptr;
        }
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string cases_temp;
    getline(cin, cases_temp);

    int cases = stoi(ltrim(rtrim(cases_temp)));

    for (int cases_itr = 0; cases_itr < cases; cases_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int m = stoi(first_multiple_input[0]);

        int n = stoi(first_multiple_input[1]);

        string t_temp_temp;
        getline(cin, t_temp_temp);

        vector<string> t_temp = split(rtrim(t_temp_temp));

        vector<char> t(n);

        for (int i = 0; i < n; i++) {
            char t_item = t_temp[i][0];

            t[i] = t_item;
        }

        string s_temp_temp;
        getline(cin, s_temp_temp);

        vector<string> s_temp = split(rtrim(s_temp_temp));

        vector<int> s(n);

        for (int i = 0; i < n; i++) {
            int s_item = stoi(s_temp[i]);

            s[i] = s_item;
        }

        string d_temp_temp;
        getline(cin, d_temp_temp);

        vector<string> d_temp = split(rtrim(d_temp_temp));

        vector<int> d(n);

        for (int i = 0; i < n; i++) {
            int d_item = stoi(d_temp[i]);

            d[i] = d_item;
        }

        vector<int> result = minimumZooNumbers(m, n, t, s, d);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << " ";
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
