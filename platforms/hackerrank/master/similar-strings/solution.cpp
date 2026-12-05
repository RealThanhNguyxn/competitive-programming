#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'similarStrings' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. STRING s
 *  3. 2D_INTEGER_ARRAY queries
 */

vector<int> similarStrings(int n, string s, vector<vector<int>> queries) {
    int q = (int)queries.size();
    vector<int> ans(q, 0);
    if (n == 0) {
        return ans;
    }
    vector<int> P(n, 0);
    vector<int> last(128, -1);
    for (int i = 0; i < n; i++) {
        unsigned char ch = (unsigned char)s[i];
        P[i] = i - last[ch];
        last[ch] = i;
    }
    vector<int> sa(n), rnk(n), tmp(n);
    for (int i = 0; i < n; i++) {
        sa[i] = i;
        rnk[i] = P[i];
    }
    for (int k = 1; k < n; k <<= 1) {
        auto cmp = [&](int i, int j) {
            if (rnk[i] != rnk[j]) {
                return rnk[i] < rnk[j];
            }
            int ri = i + k < n ? rnk[i + k] : -1;
            int rj = j + k < n ? rnk[j + k] : -1;
            return ri < rj;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++) {
            tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
        }
        rnk = tmp;
        if (rnk[sa[n - 1]] == n - 1) {
            break;
        }
    }
    vector<int> rankP(n, 0);
    for (int i = 0; i < n; i++) {
        rankP[sa[i]] = i;
    }
    vector<int> lcpArr(max(0, n - 1), 0);
    int h = 0;
    for (int i = 0; i < n; i++) {
        int r = rankP[i];
        if (r == 0) {
            continue;
        }
        int j = sa[r - 1];
        while (i + h < n && j + h < n && P[i + h] == P[j + h]) {
            h++;
        }
        lcpArr[r - 1] = h;
        if (h > 0) {
            h--;
        }
    }
    int LOG = 1;
    while ((1 << LOG) <= n) {
        LOG++;
    }
    vector<int> lg(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        lg[i] = lg[i / 2] + 1;
    }
    auto buildST = [&](const vector<int>& arr) {
        int m = (int)arr.size();
        vector<vector<int>> st(LOG, vector<int>(max(1, m), 0));
        for (int i = 0; i < m; i++) {
            st[0][i] = arr[i];
        }
        for (int j = 1; j < LOG; j++) {
            for (int i = 0; i + (1 << j) <= m; i++) {
                st[j][i] = min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
            }
        }
        return st;
    };
    auto queryMin = [&](const vector<vector<int>>& st, int l, int r) {
        int j = lg[r - l + 1];
        return min(st[j][l], st[j][r - (1 << j) + 1]);
    };
    vector<vector<int>> stP = buildST(lcpArr);
    auto lcpP = [&](int a, int b) -> int {
        if (a >= n || b >= n) {
            return 0;
        }
        if (a == b) {
            return n - a;
        }
        int ra = rankP[a];
        int rb = rankP[b];
        if (ra > rb) {
            swap(ra, rb);
        }
        return queryMin(stP, ra, rb - 1);
    };
    auto pLCP = [&](int x, int y) -> int {
        if (x == y) {
            return n - x;
        }
        int p = 0;
        while (x + p < n && y + p < n) {
            int l = lcpP(x + p, y + p);
            p += l;
            if (x + p >= n || y + p >= n) {
                break;
            }
            if (min(P[x + p], P[y + p]) <= p) {
                break;
            }
            p += 1;
        }
        return p;
    };
    vector<int> psa(n);
    for (int i = 0; i < n; i++) {
        psa[i] = i;
    }
    sort(psa.begin(), psa.end(), [&](int x, int y) {
        if (x == y) {
            return false;
        }
        int p = pLCP(x, y);
        if (p == n - x) {
            return true;
        }
        if (p == n - y) {
            return false;
        }
        int ex = (P[x + p] <= p) ? P[x + p] : 0;
        int ey = (P[y + p] <= p) ? P[y + p] : 0;
        return ex < ey;
    });
    vector<int> prank(n, 0);
    for (int i = 0; i < n; i++) {
        prank[psa[i]] = i;
    }
    vector<int> adj(max(0, n - 1), 0);
    for (int i = 0; i + 1 < n; i++) {
        adj[i] = pLCP(psa[i], psa[i + 1]);
    }
    vector<vector<int>> stA = buildST(adj);
    for (int i = 0; i < q; i++) {
        int l = queries[i][0] - 1;
        int r = queries[i][1] - 1;
        int L = r - l + 1;
        int rk = prank[l];
        int lo = 0;
        int hi = rk;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            bool okLeft = (mid == rk) || (queryMin(stA, mid, rk - 1) >= L);
            if (okLeft) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        int left = lo;
        lo = rk;
        hi = n - 1;
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            bool okRight = (mid == rk) || (queryMin(stA, rk, mid - 1) >= L);
            if (okRight) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        int right = lo;
        ans[i] = right - left + 1;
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

    string s;
    getline(cin, s);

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

    vector<int> result = similarStrings(n, s, queries);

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
