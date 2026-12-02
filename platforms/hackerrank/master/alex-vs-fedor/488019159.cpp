#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'alexFedor' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts WEIGHTED_INTEGER_GRAPH graph as parameter.
 */

/*
 * For the weighted graph, <name>:
 *
 * 1. The number of nodes is <name>_nodes.
 * 2. The number of edges is <name>_edges.
 * 3. An edge exists between <name>_from[i] and <name>_to[i]. The weight of the edge is <name>_weight[i].
 *
 */

string alexFedor(int graph_nodes, vector<int> graph_from, vector<int> graph_to, vector<int> graph_weight) {
    struct DSU {
        vector<int> p;
        DSU() {
        }
        DSU(int n) : p(n) {
            for (int i = 0; i < n; i++) {
                p[i] = i;
            }
        }
        int findRoot(int x) {
            return p[x] == x ? x : p[x] = findRoot(p[x]);
        }
        void unite(int a, int b) {
            a = findRoot(a);
            b = findRoot(b);
            if (a != b) {
                p[a] = b;
            }
        }
    };
    struct DetCalc {
        static long long modPow(long long a, long long e, long long mod) {
            long long res = 1 % mod;
            a %= mod;
            while (e > 0) {
                if (e & 1LL) {
                    res = (long long)((__int128)res * a % mod);
                }
                a = (long long)((__int128)a * a % mod);
                e >>= 1LL;
            }
            return res;
        }
        static long long detMod(vector<vector<long long>> a, long long mod) {
            int sz = (int)a.size();
            if (sz == 0) {
                return 1 % mod;
            }
            for (int i = 0; i < sz; i++) {
                for (int j = 0; j < sz; j++) {
                    a[i][j] = ((a[i][j] % mod) + mod) % mod;
                }
            }
            long long det = 1;
            for (int i = 0; i < sz; i++) {
                int piv = -1;
                for (int r = i; r < sz; r++) {
                    if (a[r][i] != 0) {
                        piv = r;
                        break;
                    }
                }
                if (piv == -1) {
                    return 0;
                }
                if (piv != i) {
                    swap(a[piv], a[i]);
                    det = (mod - det) % mod;
                }
                long long val = a[i][i];
                det = (long long)((__int128)det * val % mod);
                long long inv = modPow(val, mod - 2, mod);
                for (int r = i + 1; r < sz; r++) {
                    if (a[r][i] == 0) {
                        continue;
                    }
                    long long factor = (long long)((__int128)a[r][i] * inv % mod);
                    for (int c = i; c < sz; c++) {
                        long long sub = (long long)((__int128)factor * a[i][c] % mod);
                        a[r][c] -= sub;
                        if (a[r][c] < 0) {
                            a[r][c] += mod;
                        }
                    }
                }
            }
            return det;
        }
        static unsigned long long countFromLaplacian(const vector<vector<long long>> &lap) {
            int s = (int)lap.size();
            if (s <= 1) {
                return 1ULL;
            }
            int sz = s - 1;
            vector<vector<long long>> mat(sz, vector<long long>(sz, 0));
            for (int i = 0; i < sz; i++) {
                for (int j = 0; j < sz; j++) {
                    mat[i][j] = lap[i][j];
                }
            }
            const long long primes[3] = {1000000007LL, 998244353LL, 1004535809LL};
            long long residues[3];
            for (int pi = 0; pi < 3; pi++) {
                residues[pi] = detMod(mat, primes[pi]);
            }
            __int128 x = residues[0];
            __int128 modProd = primes[0];
            for (int pi = 1; pi < 3; pi++) {
                long long p = primes[pi];
                long long r = residues[pi];
                long long xmod = (long long)(x % p);
                long long inv = modPow((long long)(modProd % p), p - 2, p);
                long long t = (r - xmod + p) % p;
                t = (long long)((__int128)t * inv % p);
                x += modProd * t;
                modProd *= p;
            }
            return (unsigned long long)x;
        }
    };
    struct EdgeInfo {
        int u;
        int v;
        int w;
    };
    int n = graph_nodes;
    vector<EdgeInfo> edges;
    edges.reserve(graph_from.size());
    for (int i = 0; i < (int)graph_from.size(); i++) {
        int u = graph_from[i] - 1;
        int v = graph_to[i] - 1;
        int w = graph_weight[i];
        if (u < 0 || u >= n || v < 0 || v >= n) {
            continue;
        }
        if (u == v) {
            continue;
        }
        EdgeInfo e;
        e.u = u;
        e.v = v;
        e.w = w;
        edges.push_back(e);
    }
    if (n <= 1) {
        return "1/1";
    }
    vector<vector<long long>> lap(n, vector<long long>(n, 0));
    for (int i = 0; i < (int)edges.size(); i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        lap[u][u]++;
        lap[v][v]++;
        lap[u][v]--;
        lap[v][u]--;
    }
    unsigned long long totalTrees = DetCalc::countFromLaplacian(lap);
    sort(edges.begin(), edges.end(), [](const EdgeInfo &a, const EdgeInfo &b) {
        return a.w < b.w;
    });
    DSU dsu(n);
    unsigned __int128 mstCount = 1;
    size_t idx = 0;
    while (idx < edges.size()) {
        size_t j = idx;
        while (j < edges.size() && edges[j].w == edges[idx].w) {
            j++;
        }
        struct CEdge {
            int ru;
            int rv;
        };
        vector<CEdge> cedges;
        unordered_map<int, int> idMap;
        for (size_t t = idx; t < j; t++) {
            int ru = dsu.findRoot(edges[t].u);
            int rv = dsu.findRoot(edges[t].v);
            if (ru == rv) {
                continue;
            }
            auto it1 = idMap.find(ru);
            int idu;
            if (it1 == idMap.end()) {
                idu = (int)idMap.size();
                idMap[ru] = idu;
            } else {
                idu = it1->second;
            }
            auto it2 = idMap.find(rv);
            int idv;
            if (it2 == idMap.end()) {
                idv = (int)idMap.size();
                idMap[rv] = idv;
            } else {
                idv = it2->second;
            }
            CEdge ce;
            ce.ru = idu;
            ce.rv = idv;
            cedges.push_back(ce);
        }
        int cnum = (int)idMap.size();
        if (cnum > 0) {
            DSU dsu2(cnum);
            for (int t = 0; t < (int)cedges.size(); t++) {
                dsu2.unite(cedges[t].ru, cedges[t].rv);
            }
            unordered_map<int, vector<int>> compMap;
            for (int s = 0; s < cnum; s++) {
                compMap[dsu2.findRoot(s)].push_back(s);
            }
            vector<int> localIdx(cnum, -1);
            for (auto &kv : compMap) {
                vector<int> &vec = kv.second;
                int s = (int)vec.size();
                if (s <= 1) {
                    continue;
                }
                for (int t = 0; t < s; t++) {
                    localIdx[vec[t]] = t;
                }
                vector<vector<long long>> lap2(s, vector<long long>(s, 0));
                for (int t = 0; t < (int)cedges.size(); t++) {
                    int a = localIdx[cedges[t].ru];
                    int b = localIdx[cedges[t].rv];
                    if (a == -1 || b == -1) {
                        continue;
                    }
                    lap2[a][a]++;
                    lap2[b][b]++;
                    lap2[a][b]--;
                    lap2[b][a]--;
                }
                unsigned long long cnt = DetCalc::countFromLaplacian(lap2);
                mstCount *= cnt;
                for (int t = 0; t < s; t++) {
                    localIdx[vec[t]] = -1;
                }
            }
        }
        for (size_t t = idx; t < j; t++) {
            dsu.unite(edges[t].u, edges[t].v);
        }
        idx = j;
    }
    unsigned long long mstTrees = (unsigned long long)mstCount;
    auto gcdULL = [](unsigned long long a, unsigned long long b) {
        while (b != 0) {
            unsigned long long t = a % b;
            a = b;
            b = t;
        }
        return a;
    };
    unsigned long long gg = gcdULL(mstTrees, totalTrees);
    if (gg == 0) {
        gg = 1;
    }
    return to_string(mstTrees / gg) + "/" + to_string(totalTrees / gg);
}

int main()
{    ofstream fout(getenv("OUTPUT_PATH"));

    string graph_nodes_edges_temp;
    getline(cin, graph_nodes_edges_temp);

    vector<string> graph_nodes_edges = split(rtrim(graph_nodes_edges_temp));

    int graph_nodes = stoi(graph_nodes_edges[0]);
    int graph_edges = stoi(graph_nodes_edges[1]);

    vector<int> graph_from(graph_edges);
    vector<int> graph_to(graph_edges);
    vector<int> graph_weight(graph_edges);

    for (int i = 0; i < graph_edges; i++) {
        string graph_from_to_weight_temp;
        getline(cin, graph_from_to_weight_temp);

        vector<string> graph_from_to_weight = split(rtrim(graph_from_to_weight_temp));

        int graph_from_temp = stoi(graph_from_to_weight[0]);
        int graph_to_temp = stoi(graph_from_to_weight[1]);
        int graph_weight_temp = stoi(graph_from_to_weight[2]);

        graph_from[i] = graph_from_temp;
        graph_to[i] = graph_to_temp;
        graph_weight[i] = graph_weight_temp;
    }

    string result = alexFedor(graph_nodes, graph_from, graph_to, graph_weight);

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
