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
    struct SegTree {
        struct Tag {
            bool hasAssign;
            long long assignVal;
            long long p;
            long long q;
            Tag() : hasAssign(false), assignVal(0), p(0), q(0) {
            }
        };
        int n;
        vector<__int128> sumCur;
        vector<__int128> sumS;
        vector<Tag> lazy;
        SegTree(int n_) : n(n_) {
            sumCur.assign(4 * n + 4, 0);
            sumS.assign(4 * n + 4, 0);
            lazy.assign(4 * n + 4, Tag());
        }
        void applyTag(int node, int l, int r, Tag tag) {
            int len = r - l + 1;
            sumS[node] += (__int128)tag.p * sumCur[node] + (__int128)tag.q * len;
            if (tag.hasAssign) {
                sumCur[node] = (__int128)tag.assignVal * len;
            }
            Tag old = lazy[node];
            Tag composed;
            composed.hasAssign = tag.hasAssign || old.hasAssign;
            composed.assignVal = tag.hasAssign ? tag.assignVal : old.assignVal;
            composed.p = old.p + (old.hasAssign ? 0 : tag.p);
            composed.q = old.q + tag.q + (old.hasAssign ? tag.p * old.assignVal : 0);
            lazy[node] = composed;
        }
        void push(int node, int l, int r) {
            Tag tag = lazy[node];
            if (!tag.hasAssign && tag.p == 0 && tag.q == 0) {
                return;
            }
            if (l != r) {
                int mid = (l + r) / 2;
                applyTag(node * 2, l, mid, tag);
                applyTag(node * 2 + 1, mid + 1, r, tag);
            }
            lazy[node] = Tag();
        }
        void pull(int node) {
            sumCur[node] = sumCur[node * 2] + sumCur[node * 2 + 1];
            sumS[node] = sumS[node * 2] + sumS[node * 2 + 1];
        }
        void update(int node, int l, int r, int ql, int qr, Tag tag) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                applyTag(node, l, r, tag);
                return;
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            update(node * 2, l, mid, ql, qr, tag);
            update(node * 2 + 1, mid + 1, r, ql, qr, tag);
            pull(node);
        }
        void update(int l, int r, Tag tag) {
            if (l > r) {
                return;
            }
            update(1, 1, n, l, r, tag);
        }
        __int128 query(int node, int l, int r, int ql, int qr) {
            if (qr < l || r < ql) {
                return 0;
            }
            if (ql <= l && r <= qr) {
                return sumS[node];
            }
            push(node, l, r);
            int mid = (l + r) / 2;
            __int128 left = query(node * 2, l, mid, ql, qr);
            __int128 right = query(node * 2 + 1, mid + 1, r, ql, qr);
            return left + right;
        }
        __int128 query(int l, int r) {
            return query(1, 1, n, l, r);
        }
    };
    int n = (int)a.size();
    int m = (int)queries.size();
    vector<long long> ans(m, 0);
    vector<vector<int>> atR(n + 1);
    for (int i = 0; i < m; ++i) {
        int R = queries[i][1];
        atR[R].push_back(i);
    }
    SegTree seg(n);
    vector<int> st;
    st.reserve(n);
    for (int R = 1; R <= n; ++R) {
        long long val = a[R - 1];
        while (!st.empty() && (long long)a[st.back() - 1] < val) {
            st.pop_back();
        }
        int p = st.empty() ? 0 : st.back();
        st.push_back(R);
        SegTree::Tag assignTag;
        assignTag.hasAssign = true;
        assignTag.assignVal = val;
        seg.update(p + 1, R, assignTag);
        SegTree::Tag addTag;
        addTag.p = 1;
        seg.update(1, R, addTag);
        for (int idx : atR[R]) {
            int L = queries[idx][0];
            __int128 res = seg.query(L, R);
            ans[idx] = (long long)res;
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

    int m = stoi(first_multiple_input[1]);

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    vector<vector<int>> queries(m);

    for (int i = 0; i < m; i++) {
        queries[i].resize(2);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<long long> result = solve(a, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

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
