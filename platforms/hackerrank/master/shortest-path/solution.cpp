#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'shortestPath' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY a
 *  2. 2D_INTEGER_ARRAY queries
 */

vector<int> shortestPath(vector<vector<int>> a, vector<vector<int>> queries) {
    int n = (int)a.size();
    int m = (int)a[0].size();
    int q = (int)queries.size();
    const long long INF = (long long)4e18;
    vector<long long> ans(q, INF);
    function<void(int, int, vector<int> &)> solve = [&](int L, int R, vector<int> &qids) {
        if (qids.empty()) {
            return;
        }
        int mid = (L + R) / 2;
        int W = R - L + 1;
        vector<vector<long long>> dist(n, vector<long long>(n * W, INF));
        vector<long long> d(n * W);
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        for (int sr = 0; sr < n; sr++) {
            fill(d.begin(), d.end(), INF);
            using pli = pair<long long, int>;
            priority_queue<pli, vector<pli>, greater<pli>> pq;
            int s = sr * W + (mid - L);
            d[s] = a[sr][mid];
            pq.push({d[s], s});
            while (!pq.empty()) {
                pli top = pq.top();
                pq.pop();
                long long du = top.first;
                int u = top.second;
                if (du > d[u]) {
                    continue;
                }
                int ur = u / W;
                int uc = u % W + L;
                for (int dir = 0; dir < 4; dir++) {
                    int vr = ur + dr[dir];
                    int vc = uc + dc[dir];
                    if (vr < 0 || vr >= n || vc < L || vc > R) {
                        continue;
                    }
                    int v = vr * W + (vc - L);
                    long long nd = du + a[vr][vc];
                    if (nd < d[v]) {
                        d[v] = nd;
                        pq.push({nd, v});
                    }
                }
            }
            dist[sr] = d;
        }
        vector<int> leftQ;
        vector<int> rightQ;
        for (size_t qi = 0; qi < qids.size(); qi++) {
            int id = qids[qi];
            int r1 = queries[id][0];
            int c1 = queries[id][1];
            int r2 = queries[id][2];
            int c2 = queries[id][3];
            long long best = INF;
            for (int r = 0; r < n; r++) {
                long long d1 = dist[r][r1 * W + (c1 - L)];
                long long d2 = dist[r][r2 * W + (c2 - L)];
                if (d1 == INF || d2 == INF) {
                    continue;
                }
                long long cand = d1 + d2 - a[r][mid];
                if (cand < best) {
                    best = cand;
                }
            }
            if (best < ans[id]) {
                ans[id] = best;
            }
            if (c1 < mid && c2 < mid) {
                leftQ.push_back(id);
            } else if (c1 > mid && c2 > mid) {
                rightQ.push_back(id);
            }
        }
        if (L < mid) {
            solve(L, mid - 1, leftQ);
        }
        if (mid < R) {
            solve(mid + 1, R, rightQ);
        }
    };
    vector<int> all(q);
    iota(all.begin(), all.end(), 0);
    solve(0, m - 1, all);
    vector<int> res(q);
    for (int i = 0; i < q; i++) {
        res[i] = (int)ans[i];
    }
    return res;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<vector<int>> a(n);

    for (int i = 0; i < n; i++) {
        a[i].resize(m);

        string a_row_temp_temp;
        getline(cin, a_row_temp_temp);

        vector<string> a_row_temp = split(rtrim(a_row_temp_temp));

        for (int j = 0; j < m; j++) {
            int a_row_item = stoi(a_row_temp[j]);

            a[i][j] = a_row_item;
        }
    }

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(4);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 4; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<int> result = shortestPath(a, queries);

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
