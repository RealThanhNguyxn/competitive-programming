#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'roadNetwork' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts WEIGHTED_INTEGER_GRAPH road as parameter.
 */

/*
 * For the weighted graph, <name>:
 *
 * 1. The number of nodes is <name>_nodes.
 * 2. The number of edges is <name>_edges.
 * 3. An edge exists between <name>_from[i] and <name>_to[i]. The weight of the edge is <name>_weight[i].
   *
   */
  
  int roadNetwork(int road_nodes, vector<int> road_from, vector<int> road_to, vector<int> road_weight) {
    int n = road_nodes;
    int m = (int)road_from.size();
    vector<int> U(m);
    vector<int> V(m);
    vector<long long> W(m);
    for (int i = 0; i < m; i++) {
        U[i] = road_from[i] - 1;
        V[i] = road_to[i] - 1;
        W[i] = road_weight[i];
    }
    struct Dinic {
        struct Edge {
            int to;
            long long cap;
            int rev;
        };
        int N;
        vector<vector<Edge>> G;
        vector<int> level;
        vector<int> it;
        Dinic(int n = 0) {
            init(n);
        }
        void init(int n) {
            N = n;
            G.assign(N, vector<Edge>());
        }
        void addEdge(int fr, int to, long long cap) {
            Edge a;
            a.to = to;
            a.cap = cap;
            a.rev = (int)G[to].size();
            Edge b;
            b.to = fr;
            b.cap = 0;
            b.rev = (int)G[fr].size();
            G[fr].push_back(a);
            G[to].push_back(b);
        }
        void addUndirected(int u, int v, long long cap) {
            addEdge(u, v, cap);
            addEdge(v, u, cap);
        }
        bool bfs(int s, int t) {
            level.assign(N, -1);
            queue<int> q;
            level[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int v = q.front();
                q.pop();
                for (size_t i = 0; i < G[v].size(); i++) {
                    Edge& e = G[v][i];
                    if (e.cap > 0 && level[e.to] < 0) {
                        level[e.to] = level[v] + 1;
                        q.push(e.to);
                    }
                }
            }
            return level[t] >= 0;
        }
        long long dfs(int v, int t, long long f) {
            if (v == t) {
                return f;
            }
            for (int& i = it[v]; i < (int)G[v].size(); i++) {
                Edge& e = G[v][i];
                if (e.cap > 0 && level[v] < level[e.to]) {
                    long long d = dfs(e.to, t, f < e.cap ? f : e.cap);
                    if (d > 0) {
                        e.cap -= d;
                        G[e.to][e.rev].cap += d;
                        return d;
                    }
                }
            }
            return 0;
        }
        long long maxflow(int s, int t) {
            long long flow = 0;
            long long INF = (long long)4e18;
            while (bfs(s, t)) {
                it.assign(N, 0);
                long long f;
                while ((f = dfs(s, t, INF)) > 0) {
                    flow += f;
                }
            }
            return flow;
        }
        vector<char> reachable(int s) {
            vector<char> vis(N, 0);
            queue<int> q;
            vis[s] = 1;
            q.push(s);
            while (!q.empty()) {
                int v = q.front();
                q.pop();
                for (size_t i = 0; i < G[v].size(); i++) {
                    Edge& e = G[v][i];
                    if (e.cap > 0 && !vis[e.to]) {
                        vis[e.to] = 1;
                        q.push(e.to);
                    }
                }
            }
            return vis;
        }
    };
    vector<vector<pair<int, long long>>> tree(n);
    vector<vector<int>> groups;
    vector<int> allNodes;
    for (int i = 0; i < n; i++) {
        allNodes.push_back(i);
    }
    groups.push_back(allNodes);
    while ((int)groups.size() < n) {
        int idx = -1;
        for (size_t i = 0; i < groups.size(); i++) {
            if (groups[i].size() > 1) {
                idx = (int)i;
                break;
            }
        }
        if (idx == -1) {
            break;
        }
        vector<int> G = groups[idx];
        int s = G[0];
        int t = G[1];
        vector<int> comp(n, -1);
        int nodeCnt = 0;
        for (size_t gi = 0; gi < groups.size(); gi++) {
            if ((int)gi == idx) {
                for (size_t j = 0; j < groups[gi].size(); j++) {
                    comp[groups[gi][j]] = nodeCnt++;
                }
            } else {
                int id = nodeCnt++;
                for (size_t j = 0; j < groups[gi].size(); j++) {
                    comp[groups[gi][j]] = id;
                }
            }
        }
        Dinic dinic(nodeCnt);
        for (int i = 0; i < m; i++) {
            int cu = comp[U[i]];
            int cv = comp[V[i]];
            if (cu != cv) {
                dinic.addUndirected(cu, cv, W[i]);
            }
        }
        long long flow = dinic.maxflow(comp[s], comp[t]);
        vector<char> reach = dinic.reachable(comp[s]);
        vector<int> A;
        vector<int> B;
        for (size_t j = 0; j < G.size(); j++) {
            if (reach[comp[G[j]]]) {
                A.push_back(G[j]);
            } else {
                B.push_back(G[j]);
            }
        }
        tree[s].push_back(make_pair(t, flow));
        tree[t].push_back(make_pair(s, flow));
        groups[idx] = A;
        groups.push_back(B);
    }
    const long long MOD = 1000000007LL;
    long long ans = 1;
    vector<long long> pathMin(n);
    vector<int> parent(n);
    vector<int> stack;
    for (int src = 0; src < n; src++) {
        for (int i = 0; i < n; i++) {
            pathMin[i] = (long long)4e18;
            parent[i] = -1;
        }
        stack.clear();
        stack.push_back(src);
        parent[src] = src;
        pathMin[src] = (long long)4e18;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (size_t i = 0; i < tree[v].size(); i++) {
                int to = tree[v][i].first;
                long long wgt = tree[v][i].second;
                if (parent[to] == -1) {
                    parent[to] = v;
                    pathMin[to] = pathMin[v] < wgt ? pathMin[v] : wgt;
                    stack.push_back(to);
                }
            }
        }
        for (int dst = src + 1; dst < n; dst++) {
            ans = ans * (pathMin[dst] % MOD) % MOD;
        }
    }
    return (int)ans;
  }
  
  int main()
  {
    ofstream fout(getenv("OUTPUT_PATH"));

    string road_nodes_edges_temp;
    getline(cin, road_nodes_edges_temp);

    vector<string> road_nodes_edges = split(rtrim(road_nodes_edges_temp));

    int road_nodes = stoi(road_nodes_edges[0]);
    int road_edges = stoi(road_nodes_edges[1]);

    vector<int> road_from(road_edges);
    vector<int> road_to(road_edges);
    vector<int> road_weight(road_edges);

    for (int i = 0; i < road_edges; i++) {
        string road_from_to_weight_temp;
        getline(cin, road_from_to_weight_temp);

        vector<string> road_from_to_weight = split(rtrim(road_from_to_weight_temp));

        int road_from_temp = stoi(road_from_to_weight[0]);
        int road_to_temp = stoi(road_from_to_weight[1]);
        int road_weight_temp = stoi(road_from_to_weight[2]);

        road_from[i] = road_from_temp;
        road_to[i] = road_to_temp;
        road_weight[i] = road_weight_temp;
    }

    int result = roadNetwork(road_nodes, road_from, road_to, road_weight);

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
