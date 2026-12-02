#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. LONG_INTEGER h
 *  2. LONG_INTEGER v
 *  3. 2D_INTEGER_ARRAY junctions
 *  4. 2D_INTEGER_ARRAY edges
 */

long long solve(long h, long v, vector<vector<int>> junctions, vector<vector<int>> edges) {
    long long H = h;
    long long V = v;
    int n = (int)junctions.size();
    struct Edge {
        int to;
        long long hx;
        long long vy;
    };
    vector<vector<Edge>> adj(n);
    for (size_t i = 0; i < edges.size(); ++i) {
        int u = edges[i][0] - 1;
        int w = edges[i][1] - 1;
        long long hx = llabs((long long)junctions[u][0] - (long long)junctions[w][0]);
        long long vy = llabs((long long)junctions[u][1] - (long long)junctions[w][1]);
        Edge e1;
        e1.to = w;
        e1.hx = hx;
        e1.vy = vy;
        adj[u].push_back(e1);
        Edge e2;
        e2.to = u;
        e2.hx = hx;
        e2.vy = vy;
        adj[w].push_back(e2);
    }
    struct BIT {
        int n;
        vector<int> bit;
        BIT(int n_) : n(n_), bit(n_ + 2, 0) {
        }
        void add(int idx, int delta) {
            for (int i = idx + 1; i <= n; i += i & -i) {
                bit[i] += delta;
            }
        }
        int sumPrefix(int idx) {
            int res = 0;
            for (int i = idx + 1; i > 0; i -= i & -i) {
                res += bit[i];
            }
            return res;
        }
        int countLessEq(long long limit, const vector<long long>& vals) {
            int cnt = (int)(upper_bound(vals.begin(), vals.end(), limit) - vals.begin());
            if (cnt == 0) {
                return 0;
            }
            return sumPrefix(cnt - 1);
        }
    };
    auto countPairs = [&](vector<pair<long long, long long>> pts) -> long long {
        vector<pair<long long, long long>> filt;
        filt.reserve(pts.size());
        for (size_t i = 0; i < pts.size(); ++i) {
            if (pts[i].first <= H && pts[i].second <= V) {
                filt.push_back(pts[i]);
            }
        }
        pts.swap(filt);
        int m = (int)pts.size();
        if (m < 2) {
            return 0LL;
        }
        sort(pts.begin(), pts.end(), [](const pair<long long, long long>& a, const pair<long long, long long>& b) {
            if (a.first != b.first) {
                return a.first < b.first;
            }
            return a.second < b.second;
        });
        vector<long long> hs(m);
        vector<long long> allV;
        allV.reserve(m);
        for (int i = 0; i < m; ++i) {
            hs[i] = pts[i].first;
            allV.push_back(pts[i].second);
        }
        sort(allV.begin(), allV.end());
        allV.erase(unique(allV.begin(), allV.end()), allV.end());
        vector<int> vIdx(m);
        for (int i = 0; i < m; ++i) {
            vIdx[i] = (int)(lower_bound(allV.begin(), allV.end(), pts[i].second) - allV.begin());
        }
        struct QueryInfo {
            int i;
            int idx;
            long long limit;
        };
        vector<QueryInfo> queries;
        queries.reserve(m);
        for (int i = 0; i < m; ++i) {
            if (2 * pts[i].first > H) {
                break;
            }
            long long limitH = H - pts[i].first;
            int idx = (int)(upper_bound(hs.begin(), hs.end(), limitH) - hs.begin()) - 1;
            if (idx <= i) {
                continue;
            }
            QueryInfo qi;
            qi.i = i;
            qi.idx = idx;
            qi.limit = V - pts[i].second;
            queries.push_back(qi);
        }
        int qn = (int)queries.size();
        vector<long long> qans(qn, 0);
        struct SubQuery {
            int k;
            long long limit;
            int id;
            int coeff;
        };
        vector<SubQuery> subs;
        subs.reserve(2 * qn);
        for (int id = 0; id < qn; ++id) {
            SubQuery s1;
            s1.k = queries[id].idx;
            s1.limit = queries[id].limit;
            s1.id = id;
            s1.coeff = 1;
            subs.push_back(s1);
            SubQuery s2;
            s2.k = queries[id].i;
            s2.limit = queries[id].limit;
            s2.id = id;
            s2.coeff = -1;
            subs.push_back(s2);
        }
        sort(subs.begin(), subs.end(), [](const SubQuery& a, const SubQuery& b) {
            return a.k < b.k;
        });
        BIT bit((int)allV.size());
        int ptr = 0;
        for (size_t s = 0; s < subs.size(); ++s) {
            while (ptr <= subs[s].k) {
                bit.add(vIdx[ptr], 1);
                ++ptr;
            }
            qans[subs[s].id] += (long long)subs[s].coeff * bit.countLessEq(subs[s].limit, allV);
        }
        long long total = 0;
        for (int id = 0; id < qn; ++id) {
            total += qans[id];
        }
        return total;
    };
    vector<int> subSize(n, 0);
    vector<int> parentTmp(n, -1);
    vector<int> dead(n, 0);
    long long totalGood = 0;
    vector<int> compStack;
    compStack.push_back(0);
    vector<int> comp;
    vector<int> stack;
    while (!compStack.empty()) {
        int entry = compStack.back();
        compStack.pop_back();
        if (dead[entry]) {
            continue;
        }
        comp.clear();
        stack.clear();
        stack.push_back(entry);
        parentTmp[entry] = -2;
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            comp.push_back(u);
            for (Edge e : adj[u]) {
                if (!dead[e.to] && e.to != parentTmp[u]) {
                    parentTmp[e.to] = u;
                    stack.push_back(e.to);
                }
            }
        }
        for (int i = (int)comp.size() - 1; i >= 0; --i) {
            int u = comp[i];
            subSize[u] = 1;
            for (Edge e : adj[u]) {
                if (!dead[e.to] && e.to != parentTmp[u]) {
                    subSize[u] += subSize[e.to];
                }
            }
        }
        int total = (int)comp.size();
        int centroid = entry;
        for (int u : comp) {
            int maxPart = total - subSize[u];
            for (Edge e : adj[u]) {
                if (!dead[e.to] && e.to != parentTmp[u]) {
                    maxPart = max(maxPart, subSize[e.to]);
                }
            }
            if (maxPart * 2 <= total) {
                centroid = u;
                break;
            }
        }
        vector<pair<long long, long long>> allPoints;
        allPoints.push_back(make_pair(0LL, 0LL));
        for (Edge e : adj[centroid]) {
            if (dead[e.to]) {
                continue;
            }
            vector<pair<long long, long long>> subPoints;
            struct Item {
                int u;
                int p;
                long long hh;
                long long vv;
            };
            vector<Item> st;
            Item start;
            start.u = e.to;
            start.p = centroid;
            start.hh = e.hx;
            start.vv = e.vy;
            st.push_back(start);
            while (!st.empty()) {
                Item cur = st.back();
                st.pop_back();
                if (cur.hh > H || cur.vv > V) {
                    continue;
                }
                subPoints.push_back(make_pair(cur.hh, cur.vv));
                for (Edge ee : adj[cur.u]) {
                    if (!dead[ee.to] && ee.to != cur.p) {
                        Item nxt;
                        nxt.u = ee.to;
                        nxt.p = cur.u;
                        nxt.hh = cur.hh + ee.hx;
                        nxt.vv = cur.vv + ee.vy;
                        st.push_back(nxt);
                    }
                }
            }
            totalGood -= countPairs(subPoints);
            allPoints.insert(allPoints.end(), subPoints.begin(), subPoints.end());
        }
        totalGood += countPairs(allPoints);
        dead[centroid] = 1;
        for (Edge e : adj[centroid]) {
            if (!dead[e.to]) {
                compStack.push_back(e.to);
            }
        }
    }
    long long totalPairs = (long long)n * (n - 1) / 2;
    return totalPairs - totalGood;

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    long h = stol(first_multiple_input[1]);

    long v = stol(first_multiple_input[2]);

    vector<vector<int>> junctions(n);

    for (int i = 0; i < n; i++) {
        junctions[i].resize(2);

        string junctions_row_temp_temp;
        getline(cin, junctions_row_temp_temp);

        vector<string> junctions_row_temp = split(rtrim(junctions_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int junctions_row_item = stoi(junctions_row_temp[j]);

            junctions[i][j] = junctions_row_item;
        }
    }

    vector<vector<int>> edges(n - 1);

    for (int i = 0; i < n - 1; i++) {
        edges[i].resize(2);

        string edges_row_temp_temp;
        getline(cin, edges_row_temp_temp);

        vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int edges_row_item = stoi(edges_row_temp[j]);

            edges[i][j] = edges_row_item;
        }
    }

    long long result = solve(h, v, junctions, edges);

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
