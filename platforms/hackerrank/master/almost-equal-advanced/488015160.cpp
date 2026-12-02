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
 *  1. INTEGER_ARRAY h
 *  2. 2D_INTEGER_ARRAY queries
 */

vector<long long> solve(vector<int> h, vector<vector<int>> queries, int k) {
    int n = (int)h.size();
    int q = (int)queries.size();
    vector<long long> ans(q, 0);
    if (n == 0 || q == 0) {
        return ans;
    }
    vector<long long> vals(h.begin(), h.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<int> comp(n, 0);
    vector<int> leftIdx(n, 0);
    vector<int> rightIdx(n, 0);
    for (int i = 0; i < n; i++) {
        comp[i] = lower_bound(vals.begin(), vals.end(), (long long)h[i]) - vals.begin();
        leftIdx[i] = lower_bound(vals.begin(), vals.end(), (long long)h[i] - k) - vals.begin();
        rightIdx[i] = upper_bound(vals.begin(), vals.end(), (long long)h[i] + k) - vals.begin() - 1;
    }
    struct Hilbert {
        static long long calc(int x, int y, int pow, int rot) {
            if (pow == 0) {
                return 0;
            }
            int h = 1 << (pow - 1);
            int seg = (x < h ? (y < h ? 0 : 3) : (y < h ? 1 : 2));
            seg = (seg + rot) & 3;
            const int rotateDelta[4] = {3, 0, 0, 1};
            int nx = x & (h - 1);
            int ny = y & (h - 1);
            int nrot = (rot + rotateDelta[seg]) & 3;
            long long subSquareSize = 1LL << (2 * pow - 2);
            long long ans = seg * subSquareSize;
            long long add = calc(nx, ny, pow - 1, nrot);
            ans += (seg == 1 || seg == 2) ? add : (subSquareSize - add - 1);
            return ans;
        }
    };
    struct Query {
        int l;
        int r;
        int idx;
        long long ord;
    };
    vector<Query> qs(q);
    for (int i = 0; i < q; i++) {
        int l = queries[i][0];
        int r = queries[i][1];
        if (l > r) {
            int tmp = l;
            l = r;
            r = tmp;
        }
        qs[i].l = l;
        qs[i].r = r;
        qs[i].idx = i;
        qs[i].ord = Hilbert::calc(l, r, 21, 0);
    }
    sort(qs.begin(), qs.end(), [](const Query& a, const Query& b) {
        return a.ord < b.ord;
    });
    struct Fenwick {
        int n;
        vector<int> bit;
        Fenwick() {
            n = 0;
        }
        Fenwick(int n_) {
            init(n_);
        }
        void init(int n_) {
            n = n_;
            bit.assign(n + 1, 0);
        }
        void add(int idx, int delta) {
            for (int i = idx + 1; i <= n; i += i & -i) {
                bit[i] += delta;
            }
        }
        int sumPrefix(int idx) const {
            int s = 0;
            for (int i = idx + 1; i > 0; i -= i & -i) {
                s += bit[i];
            }
            return s;
        }
        int rangeSum(int l, int r) const {
            if (l > r) {
                return 0;
            }
            int res = sumPrefix(r);
            if (l > 0) {
                res -= sumPrefix(l - 1);
            }
            return res;
        }
    };
    Fenwick ft(m);
    long long curAns = 0;
    int curL = 0;
    int curR = -1;
    auto addPos = [&](int pos) {
        curAns += ft.rangeSum(leftIdx[pos], rightIdx[pos]);
        ft.add(comp[pos], 1);
    };
    auto removePos = [&](int pos) {
        ft.add(comp[pos], -1);
        curAns -= ft.rangeSum(leftIdx[pos], rightIdx[pos]);
    };
    for (int i = 0; i < q; i++) {
        int l = qs[i].l;
        int r = qs[i].r;
        while (curL > l) {
            curL--;
            addPos(curL);
        }
        while (curR < r) {
            curR++;
            addPos(curR);
        }
        while (curL < l) {
            removePos(curL);
            curL++;
        }
        while (curR > r) {
            removePos(curR);
            curR--;
        }
        ans[qs[i].idx] = curAns;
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

    int k = stoi(first_multiple_input[1]);

    string h_temp_temp;
    getline(cin, h_temp_temp);

    vector<string> h_temp = split(rtrim(h_temp_temp));

    vector<int> h(n);

    for (int i = 0; i < n; i++) {
        int h_item = stoi(h_temp[i]);

        h[i] = h_item;
    }

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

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

    vector<long long> result = solve(h, queries, k);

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
