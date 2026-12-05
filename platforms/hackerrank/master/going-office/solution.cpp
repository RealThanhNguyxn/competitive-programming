#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <queue>
#include <unordered_map>
#include <utility>
#include <functional>
using namespace std;

int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    int M;
    if (!(cin >> N >> M)) {
        return 0;
    }
    vector<int> U(M);
    vector<int> V(M);
    vector<int> W(M);
    vector<vector<pair<int, int>>> adj(N);
    vector<vector<int>> adjId(N);
    unordered_map<long long, int> edgeId;
    edgeId.reserve(M * 2);
    for (int i = 0; i < M; i++) {
        int u;
        int v;
        int w;
        cin >> u >> v >> w;
        U[i] = u;
        V[i] = v;
        W[i] = w;
        adj[u].push_back(make_pair(v, w));
        adjId[u].push_back(i);
        adj[v].push_back(make_pair(u, w));
        adjId[v].push_back(i);
        int a = u < v ? u : v;
        int b = u < v ? v : u;
        long long key = ((long long)a << 32) | (unsigned int)b;
        edgeId[key] = i;
    }
    int S;
    int D;
    cin >> S >> D;
    int Q;
    cin >> Q;
    vector<pair<int, int>> queries(Q);
    for (int i = 0; i < Q; i++) {
        cin >> queries[i].first >> queries[i].second;
    }
    const long long INF = (long long)4e18;
    auto dijkstra = [&](int src, vector<long long>& dist, vector<int>& parNode, vector<int>& parEdge) {
        dist.assign(N, INF);
        parNode.assign(N, -1);
        parEdge.assign(N, -1);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        dist[src] = 0;
        pq.push(make_pair(0LL, src));
        while (!pq.empty()) {
            pair<long long, int> cur = pq.top();
            pq.pop();
            long long d = cur.first;
            int v = cur.second;
            if (d != dist[v]) {
                continue;
            }
            for (size_t i = 0; i < adj[v].size(); i++) {
                int to = adj[v][i].first;
                int w = adj[v][i].second;
                if (dist[to] > d + w) {
                    dist[to] = d + w;
                    parNode[to] = v;
                    parEdge[to] = adjId[v][i];
                    pq.push(make_pair(dist[to], to));
                }
            }
        }
    };
    vector<long long> distS;
    vector<long long> distD;
    vector<int> parNodeS;
    vector<int> parEdgeS;
    vector<int> parNodeD;
    vector<int> parEdgeD;
    dijkstra(S, distS, parNodeS, parEdgeS);
    dijkstra(D, distD, parNodeD, parEdgeD);
    string out;
    if (distS[D] == INF) {
        for (int i = 0; i < Q; i++) {
            out += "Infinity\n";
        }
        cout << out;
        return 0;
    }
    long long D0 = distS[D];
    vector<int> pathNodes;
    vector<int> pathEdges;
    int curNode = D;
    while (curNode != S) {
        pathNodes.push_back(curNode);
        pathEdges.push_back(parEdgeS[curNode]);
        curNode = parNodeS[curNode];
    }
    pathNodes.push_back(S);
    reverse(pathNodes.begin(), pathNodes.end());
    reverse(pathEdges.begin(), pathEdges.end());
    int L = (int)pathEdges.size();
    vector<int> idxOnPath(N, -1);
    for (int i = 0; i < (int)pathNodes.size(); i++) {
        idxOnPath[pathNodes[i]] = i;
    }
    vector<int> edgePathIdx(M, -1);
    for (int i = 0; i < L; i++) {
        edgePathIdx[pathEdges[i]] = i;
    }
    vector<int> orderS(N);
    for (int i = 0; i < N; i++) {
        orderS[i] = i;
    }
    sort(orderS.begin(), orderS.end(), [&](int a, int b) {
        return distS[a] < distS[b];
    });
    vector<int> leftPos(N, -1);
    for (int i = 0; i < N; i++) {
        if (idxOnPath[i] >= 0) {
            leftPos[i] = idxOnPath[i];
        }
    }
    for (int oi = 0; oi < N; oi++) {
        int v = orderS[oi];
        if (distS[v] == INF || leftPos[v] < 0) {
            continue;
        }
        for (size_t i = 0; i < adj[v].size(); i++) {
            int to = adj[v][i].first;
            int w = adj[v][i].second;
            if (distS[v] + w == distS[to] && leftPos[to] < leftPos[v]) {
                leftPos[to] = leftPos[v];
            }
        }
    }
    vector<int> orderD(N);
    for (int i = 0; i < N; i++) {
        orderD[i] = i;
    }
    sort(orderD.begin(), orderD.end(), [&](int a, int b) {
        return distD[a] < distD[b];
    });
    const int INFPOS = 1000000000;
    vector<int> rightPos(N, INFPOS);
    for (int i = 0; i < N; i++) {
        if (idxOnPath[i] >= 0) {
            rightPos[i] = idxOnPath[i];
        }
    }
    for (int oi = 0; oi < N; oi++) {
        int v = orderD[oi];
        if (distD[v] == INF || rightPos[v] == INFPOS) {
            continue;
        }
        for (size_t i = 0; i < adj[v].size(); i++) {
            int to = adj[v][i].first;
            int w = adj[v][i].second;
            if (distD[v] + w == distD[to] && rightPos[to] > rightPos[v]) {
                rightPos[to] = rightPos[v];
            }
        }
    }
    struct Interval {
        long long cand;
        int l;
        int r;
    };
    vector<Interval> intervals;
    intervals.reserve(2 * M);
    for (int i = 0; i < M; i++) {
        if (edgePathIdx[i] >= 0) {
            continue;
        }
        int u = U[i];
        int v = V[i];
        long long w = W[i];
        if (distS[u] != INF && distD[v] != INF && leftPos[u] >= 0 && rightPos[v] != INFPOS && leftPos[u] < rightPos[v]) {
            Interval in;
            in.cand = distS[u] + w + distD[v];
            in.l = leftPos[u];
            in.r = rightPos[v] - 1;
            intervals.push_back(in);
        }
        if (distS[v] != INF && distD[u] != INF && leftPos[v] >= 0 && rightPos[u] != INFPOS && leftPos[v] < rightPos[u]) {
            Interval in;
            in.cand = distS[v] + w + distD[u];
            in.l = leftPos[v];
            in.r = rightPos[u] - 1;
            intervals.push_back(in);
        }
    }
    sort(intervals.begin(), intervals.end(), [&](const Interval& a, const Interval& b) {
        return a.cand < b.cand;
    });
    vector<long long> best(L, INF);
    vector<int> dsu(L + 1);
    for (int i = 0; i <= L; i++) {
        dsu[i] = i;
    }
    function<int(int)> findRoot = [&](int x) -> int {
        int root = x;
        while (dsu[root] != root) {
            root = dsu[root];
        }
        while (dsu[x] != x) {
            int nxt = dsu[x];
            dsu[x] = root;
            x = nxt;
        }
        return root;
    };
    for (size_t i = 0; i < intervals.size(); i++) {
        int l = intervals[i].l;
        int r = intervals[i].r;
        if (l < 0) {
            l = 0;
        }
        if (r >= L) {
            r = L - 1;
        }
        int idx = findRoot(l);
        while (idx <= r) {
            best[idx] = intervals[i].cand;
            dsu[idx] = idx + 1;
            idx = findRoot(idx);
        }
    }
    for (int i = 0; i < Q; i++) {
        int u = queries[i].first;
        int v = queries[i].second;
        int a = u < v ? u : v;
        int b = u < v ? v : u;
        long long key = ((long long)a << 32) | (unsigned int)b;
        auto it = edgeId.find(key);
        long long ans = D0;
        if (it != edgeId.end()) {
            int pidx = edgePathIdx[it->second];
            if (pidx >= 0) {
                ans = best[pidx];
            }
        }
        if (ans == INF) {
            out += "Infinity\n";
        } else {
            out += to_string(ans);
            out += '\n';
        }
    }
    cout << out;
    return 0;
}
