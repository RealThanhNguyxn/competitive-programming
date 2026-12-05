#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'verticalPaths' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY paths
 *  3. 2D_INTEGER_ARRAY edges
 */

long long verticalPaths(int n, vector<vector<int>> paths, vector<vector<int>> edges) {
    const vector<vector<int>> &edgeData = paths;
    const vector<vector<int>> &pathData = edges;
    if (n <= 1 || pathData.empty()) {
        return 0;
    }
    vector<vector<pair<int, int>>> adj(n);
    for (int i = 0; i < (int)edgeData.size(); i++) {
        if (edgeData[i].size() < 3) {
            continue;
        }
        int a = edgeData[i][0] - 1;
        int b = edgeData[i][1] - 1;
        int d = edgeData[i][2];
        if (a < 0 || a >= n || b < 0 || b >= n) {
            continue;
        }
        adj[a].push_back(make_pair(b, d));
        adj[b].push_back(make_pair(a, d));
    }
    vector<int> parentArr(n, -1);
    vector<int> depthArr(n, 0);
    vector<int> tinArr(n, 0);
    vector<int> toutArr(n, 0);
    vector<int> edgeCapPar(n, INT_MAX);
    struct Frame {
        int u;
        int p;
        int idx;
    };
    vector<Frame> stackVec;
    stackVec.push_back(Frame{0, -1, 0});
    int timerVal = 0;
    while (!stackVec.empty()) {
        int u = stackVec.back().u;
        int p = stackVec.back().p;
        if (stackVec.back().idx == 0) {
            tinArr[u] = timerVal++;
        }
        if (stackVec.back().idx < (int)adj[u].size()) {
            int v = adj[u][stackVec.back().idx].first;
            int cap = adj[u][stackVec.back().idx].second;
            stackVec.back().idx++;
            if (v == p) {
                continue;
            }
            parentArr[v] = u;
            depthArr[v] = depthArr[u] + 1;
            edgeCapPar[v] = cap;
            stackVec.push_back(Frame{v, u, 0});
        } else {
            toutArr[u] = timerVal - 1;
            stackVec.pop_back();
        }
    }
    const int LOGV = 20;
    vector<vector<int>> upTable(LOGV, vector<int>(n, -1));
    vector<vector<int>> mnTable(LOGV, vector<int>(n, INT_MAX));
    for (int v = 0; v < n; v++) {
        upTable[0][v] = parentArr[v];
        mnTable[0][v] = edgeCapPar[v];
    }
    for (int k = 1; k < LOGV; k++) {
        for (int v = 0; v < n; v++) {
            int mid = upTable[k - 1][v];
            upTable[k][v] = mid == -1 ? -1 : upTable[k - 1][mid];
            mnTable[k][v] = min(mnTable[k - 1][v], mid == -1 ? INT_MAX : mnTable[k - 1][mid]);
        }
    }
    auto isAncestor = [&](int a, int b) {
        return tinArr[a] <= tinArr[b] && toutArr[b] <= toutArr[a];
    };
    auto getLca = [&](int a, int b) {
        if (isAncestor(a, b)) {
            return a;
        }
        if (isAncestor(b, a)) {
            return b;
        }
        for (int k = LOGV - 1; k >= 0; k--) {
            int anc = upTable[k][a];
            if (anc != -1 && !isAncestor(anc, b)) {
                a = anc;
            }
        }
        return parentArr[a];
    };
    auto queryMinEdge = [&](int anc, int desc) {
        int res = INT_MAX;
        int diff = depthArr[desc] - depthArr[anc];
        int cur = desc;
        for (int k = 0; k < LOGV; k++) {
            if (diff & (1 << k)) {
                res = min(res, mnTable[k][cur]);
                cur = upTable[k][cur];
            }
        }
        return res;
    };
    vector<int> pts;
    pts.push_back(0);
    for (int i = 0; i < (int)pathData.size(); i++) {
        if (pathData[i].size() < 3) {
            continue;
        }
        int u = pathData[i][0] - 1;
        int v = pathData[i][1] - 1;
        if (u >= 0 && u < n) {
            pts.push_back(u);
        }
        if (v >= 0 && v < n) {
            pts.push_back(v);
        }
    }
    sort(pts.begin(), pts.end(), [&](int a, int b) {
        return tinArr[a] < tinArr[b];
    });
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    vector<int> allNodes = pts;
    for (int i = 0; i + 1 < (int)pts.size(); i++) {
        allNodes.push_back(getLca(pts[i], pts[i + 1]));
    }
    sort(allNodes.begin(), allNodes.end(), [&](int a, int b) {
        return tinArr[a] < tinArr[b];
    });
    allNodes.erase(unique(allNodes.begin(), allNodes.end()), allNodes.end());
    int nv = (int)allNodes.size();
    unordered_map<int, int> idMap;
    idMap.reserve(nv * 2);
    for (int i = 0; i < nv; i++) {
        idMap[allNodes[i]] = i;
    }
    vector<int> vpar(nv, -1);
    vector<int> vcap(nv, 0);
    vector<int> stack2;
    for (int i = 0; i < nv; i++) {
        int x = allNodes[i];
        while (!stack2.empty() && !isAncestor(stack2.back(), x)) {
            stack2.pop_back();
        }
        if (!stack2.empty()) {
            vpar[i] = idMap[stack2.back()];
            vcap[i] = queryMinEdge(stack2.back(), x);
        }
        stack2.push_back(x);
    }
    struct MinCostFlow {
        struct Edge {
            int to;
            long long cap;
            long long cost;
            int rev;
        };
        int N;
        vector<vector<Edge>> G;
        MinCostFlow(int n = 0) {
            init(n);
        }
        void init(int n) {
            N = n;
            G.assign(N, vector<Edge>());
        }
        void addEdge(int u, int v, long long cap, long long cost) {
            Edge a;
            a.to = v;
            a.cap = cap;
            a.cost = cost;
            a.rev = (int)G[v].size();
            Edge b;
            b.to = u;
            b.cap = 0;
            b.cost = -cost;
            b.rev = (int)G[u].size();
            G[u].push_back(a);
            G[v].push_back(b);
        }
        pair<long long, long long> minCostFlow(int s, int t, long long maxf) {
            const long long INF = (long long)4e18;
            long long flow = 0;
            long long cost = 0;
            vector<long long> potential(N, INF);
            vector<long long> dist(N, INF);
            vector<int> prevv(N, -1);
            vector<int> preve(N, -1);
            potential[s] = 0;
            queue<int> qq;
            vector<char> inq(N, 0);
            qq.push(s);
            inq[s] = 1;
            while (!qq.empty()) {
                int u = qq.front();
                qq.pop();
                inq[u] = 0;
                for (int i = 0; i < (int)G[u].size(); i++) {
                    Edge &e = G[u][i];
                    if (e.cap > 0 && potential[e.to] > potential[u] + e.cost) {
                        potential[e.to] = potential[u] + e.cost;
                        if (!inq[e.to]) {
                            qq.push(e.to);
                            inq[e.to] = 1;
                        }
                    }
                }
            }
            for (int v = 0; v < N; v++) {
                if (potential[v] == INF) {
                    potential[v] = 0;
                }
            }
            while (flow < maxf) {
                fill(dist.begin(), dist.end(), INF);
                dist[s] = 0;
                priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
                pq.push(make_pair(0LL, s));
                while (!pq.empty()) {
                    pair<long long, int> cur = pq.top();
                    pq.pop();
                    long long d = cur.first;
                    int v = cur.second;
                    if (dist[v] < d) {
                        continue;
                    }
                    for (int i = 0; i < (int)G[v].size(); i++) {
                        Edge &e = G[v][i];
                        if (e.cap > 0) {
                            long long nd = dist[v] + e.cost + potential[v] - potential[e.to];
                            if (dist[e.to] > nd) {
                                dist[e.to] = nd;
                                prevv[e.to] = v;
                                preve[e.to] = i;
                                pq.push(make_pair(nd, e.to));
                            }
                        }
                    }
                }
                if (dist[t] == INF) {
                    break;
                }
                for (int v = 0; v < N; v++) {
                    if (dist[v] < INF) {
                        potential[v] += dist[v];
                    }
                }
                long long addf = maxf - flow;
                long long pathCost = 0;
                for (int v = t; v != s; v = prevv[v]) {
                    addf = min(addf, G[prevv[v]][preve[v]].cap);
                    pathCost += G[prevv[v]][preve[v]].cost;
                }
                flow += addf;
                cost += addf * pathCost;
                for (int v = t; v != s; v = prevv[v]) {
                    Edge &e = G[prevv[v]][preve[v]];
                    e.cap -= addf;
                    G[v][e.rev].cap += addf;
                }
            }
            return make_pair(flow, cost);
        }
    };
    int SS = nv;
    int TT = nv + 1;
    MinCostFlow mcmf(nv + 2);
    vector<long long> childSum(nv, 0);
    for (int i = 0; i < nv; i++) {
        if (vpar[i] != -1) {
            childSum[vpar[i]] += vcap[i];
            mcmf.addEdge(vpar[i], i, vcap[i], 0);
        }
    }
    for (int i = 0; i < (int)pathData.size(); i++) {
        if (pathData[i].size() < 3) {
            continue;
        }
        int u = pathData[i][0] - 1;
        int v = pathData[i][1] - 1;
        long long c = pathData[i][2];
        if (u < 0 || u >= n || v < 0 || v >= n) {
            continue;
        }
        if (!isAncestor(u, v)) {
            if (isAncestor(v, u)) {
                swap(u, v);
            } else {
                continue;
            }
        }
        auto it1 = idMap.find(u);
        auto it2 = idMap.find(v);
        if (it1 == idMap.end() || it2 == idMap.end()) {
            continue;
        }
        mcmf.addEdge(it1->second, it2->second, 1, -c);
    }
    long long totalSupply = 0;
    for (int i = 0; i < nv; i++) {
        long long parentCap = vpar[i] == -1 ? 0 : vcap[i];
        long long supply = childSum[i] - parentCap;
        if (supply > 0) {
            mcmf.addEdge(SS, i, supply, 0);
            totalSupply += supply;
        } else if (supply < 0) {
            mcmf.addEdge(i, TT, -supply, 0);
        }
    }
    pair<long long, long long> res = mcmf.minCostFlow(SS, TT, totalSupply);
    long long answer = -res.second;
    if (answer < 0) {
        answer = 0;
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        vector<vector<int>> paths(n - 1);

        for (int i = 0; i < n - 1; i++) {
            paths[i].resize(3);

            string paths_row_temp_temp;
            getline(cin, paths_row_temp_temp);

            vector<string> paths_row_temp = split(rtrim(paths_row_temp_temp));

            for (int j = 0; j < 3; j++) {
                int paths_row_item = stoi(paths_row_temp[j]);

                paths[i][j] = paths_row_item;
            }
        }

        vector<vector<int>> edges(m);

        for (int i = 0; i < m; i++) {
            edges[i].resize(3);

            string edges_row_temp_temp;
            getline(cin, edges_row_temp_temp);

            vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

            for (int j = 0; j < 3; j++) {
                int edges_row_item = stoi(edges_row_temp[j]);
            edges[i][j] = edges_row_item;
        }
    }

    long long result = verticalPaths(n, paths, edges);

    fout << result << "\n";
    }    fout.close();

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
