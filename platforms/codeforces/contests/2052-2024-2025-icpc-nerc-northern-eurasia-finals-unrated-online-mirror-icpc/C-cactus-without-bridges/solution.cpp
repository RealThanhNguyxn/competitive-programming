#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
};

struct Cycle {
    vector<int> verts; // v[i]
    vector<int> eids;  // edge between v[i] and v[(i+1)%k]
};

static const long long INF64 = (1LL << 60);

int n, m;
vector<Edge> edges;
vector<vector<pair<int,int>>> g; // (to, edge_id)

// For cycle decomposition
vector<int> parentV, parentE, depthD, vis;
vector<int> edgeCycle; // which cycle an edge belongs to
vector<Cycle> cycles;
vector<vector<int>> vertexCycles;

// For labeling
vector<long long> ansLabel;

// Memo for parity DP on bipartite tree
unordered_map<long long, int> memoParC;
unordered_map<long long, int> memoParV;

bool ok = true;

// key encoding for memo: (a,b) -> 64-bit
static inline long long key2(int a, int b) {
    return ( (long long)a << 32 ) ^ (unsigned int)(b + 1); // b can be -1
}

int other(int eid, int x) {
    return edges[eid].u ^ edges[eid].v ^ x;
}

// DFS to extract cycles in cactus
void dfs_cycles(int u, int peid) {
    vis[u] = 1;
    for (auto [v, eid] : g[u]) {
        if (eid == peid) continue;
        if (!vis[v]) {
            parentV[v] = u;
            parentE[v] = eid;
            depthD[v] = depthD[u] + 1;
            dfs_cycles(v, eid);
        } else if (depthD[v] < depthD[u]) {
            // back-edge u -> ancestor v
            if (edgeCycle[eid] != -1) continue; // already used
            vector<int> pathVerts;
            vector<int> pathEdges;
            int x = u;
            pathVerts.push_back(x);
            while (x != v) {
                int pe = parentE[x];
                pathEdges.push_back(pe);
                x = parentV[x];
                pathVerts.push_back(x);
            }
            // pathVerts = [u, ..., v], reverse -> [v, ..., u]
            reverse(pathVerts.begin(), pathVerts.end());
            reverse(pathEdges.begin(), pathEdges.end());

            Cycle cyc;
            cyc.verts = pathVerts;
            cyc.eids = pathEdges;
            cyc.eids.push_back(eid); // closes u -> v

            int cid = (int)cycles.size();
            cycles.push_back(cyc);

            for (int ce : cyc.eids) {
                if (edgeCycle[ce] != -1 && edgeCycle[ce] != cid) {
                    // Shouldn't happen in a cactus
                    ok = false;
                }
                edgeCycle[ce] = cid;
            }
        }
    }
}

// ---------- Parity DP on bipartite tree ----------
// parV(v, parentCycle): XOR of parC(childCycle, v) for child cycles attached to v except parentCycle
int parC(int cid, int parentVertex); // forward

int parV(int v, int parentCycle) {
    long long K = key2(v, parentCycle);
    auto it = memoParV.find(K);
    if (it != memoParV.end()) return it->second;

    int x = 0;
    for (int c2 : vertexCycles[v]) {
        if (c2 == parentCycle) continue;
        x ^= parC(c2, v);
    }
    memoParV[K] = x;
    return x;
}

// parC(cid, parentVertex): parity of subtree rooted at cycle cid, not going back through parentVertex
int parC(int cid, int parentVertex) {
    long long K = key2(cid, parentVertex);
    auto it = memoParC.find(K);
    if (it != memoParC.end()) return it->second;

    const auto &cyc = cycles[cid];
    int k = (int)cyc.verts.size();
    int x = (k & 1); // current cycle odd?
    for (int v : cyc.verts) {
        if (v == parentVertex) continue;
        x ^= parV(v, cid);
    }
    memoParC[K] = x;
    return x;
}

// ---------- Assignment phase ----------

void assignC(int cid, int parentVertex, long long baseShift); // forward
void assignV(int v, int parentCycle, long long p1, long long p2);

// Solve subset-sign for weights d[i] in {1,2}: choose signs s.t. sum(sign*d)=0
bool chooseSigns(const vector<int>& d, vector<int>& sign) {
    int c1 = 0, c2 = 0;
    for (int x : d) {
        if (x == 1) c1++;
        else if (x == 2) c2++;
        else return false;
    }
    int W = c1 + 2 * c2;
    if (W & 1) return false;
    int target = W / 2; // sum of positive weights

    // choose p2 (#positive among 2's), p1 (#positive among 1's)
    int lowP2 = max(0, (target - c1 + 1) / 2); // ceil((target-c1)/2)
    int highP2 = min(c2, target / 2);
    if (lowP2 > highP2) return false;
    int p2 = lowP2;
    int p1 = target - 2 * p2;
    if (p1 < 0 || p1 > c1) return false;

    sign.assign((int)d.size(), -1);
    for (int i = 0; i < (int)d.size(); i++) {
        if (d[i] == 1 && p1 > 0) {
            sign[i] = +1;
            p1--;
        }
    }
    for (int i = 0; i < (int)d.size(); i++) {
        if (d[i] == 2 && p2 > 0) {
            sign[i] = +1;
            p2--;
        }
    }
    return true;
}

// Assign all child cycle-subtrees attached to vertex v (excluding parentCycle)
// so that together with parent pair {p1,p2}, the labels at v become a full interval.
void assignV(int v, int parentCycle, long long p1, long long p2) {
    vector<int> evenChildren, oddChildren;
    for (int c2 : vertexCycles[v]) {
        if (c2 == parentCycle) continue;
        int pc = parC(c2, v);
        if (pc == 0) evenChildren.push_back(c2);
        else oddChildren.push_back(c2);
    }

    int pv = parV(v, parentCycle);
    long long a = min(p1, p2), b = max(p1, p2);

    // By construction from parent cycle:
    // if pv==0, parent pair diff should be 1
    // if pv==1, parent pair diff should be 2
    if ((pv == 0 && b - a != 1) || (pv == 1 && b - a != 2)) {
        ok = false;
        return;
    }

    auto placeChild = [&](int childCid, long long targetLow) {
        // child root pair canonical:
        // parity 0 -> {0,1} (min=0)
        // parity 1 -> {1,3} (min=1)
        int pc = parC(childCid, v);
        long long canonMin = (pc == 0 ? 0LL : 1LL);
        long long childBaseShift = targetLow - canonMin;
        assignC(childCid, v, childBaseShift);
    };

    if (pv == 0) {
        // child union should be a full interval placed on the right side of parent pair
        long long cur = b + 1;

        // pair odd children in blocks of 4: {cur,cur+2} and {cur+1,cur+3}
        for (int i = 0; i + 1 < (int)oddChildren.size(); i += 2) {
            placeChild(oddChildren[i], cur);       // root pair -> {cur, cur+2}
            placeChild(oddChildren[i + 1], cur);   // but canonical odd child is {1,3}; same low => {cur,cur+2}
            // Wait: both would map to same slots. Need second one shifted by +1 to get {cur+1,cur+3}
            // Fix:
        }
        // We need careful placement; do it explicitly instead:
        cur = b + 1;
        for (int i = 0; i + 1 < (int)oddChildren.size(); i += 2) {
            // child A -> {cur, cur+2} => canon {1,3} shifted by (cur-1)
            assignC(oddChildren[i], v, cur - 1);
            // child B -> {cur+1, cur+3} => shift by cur
            assignC(oddChildren[i + 1], v, cur);
            cur += 4;
        }
        if ((int)oddChildren.size() & 1) {
            ok = false;
            return;
        }

        for (int c2 : evenChildren) {
            // even child canonical {0,1} -> {cur,cur+1}
            assignC(c2, v, cur);
            cur += 2;
        }

    } else {
        // pv == 1: child union is "defect", and parent pair fills the holes.
        // Need one odd child first (canonical {1,3}) placed at start x=a:
        // shift = a, because {1,3}+a = {a+1, a+3}; holes are {a, a+2} = parent pair.
        if (oddChildren.empty()) {
            ok = false;
            return;
        }

        long long cur = a;
        assignC(oddChildren[0], v, cur);
        cur += 4;

        // remaining odd children in pairs
        for (int i = 1; i + 1 < (int)oddChildren.size(); i += 2) {
            // block [cur..cur+3]
            // child A -> {cur,cur+2}: shift = cur-1 (odd canonical min is 1)
            assignC(oddChildren[i], v, cur - 1);
            // child B -> {cur+1,cur+3}: shift = cur
            assignC(oddChildren[i + 1], v, cur);
            cur += 4;
        }
        if (((int)oddChildren.size() - 1) & 1) {
            ok = false;
            return;
        }

        for (int c2 : evenChildren) {
            // even child -> consecutive pair
            assignC(c2, v, cur);
            cur += 2;
        }
    }
}

// Assign labels inside cycle-subtree rooted at cycle cid, attached to parent via parentVertex.
// baseShift = absolute shift applied so that the root pair becomes canonical shifted by baseShift:
//   if subtree parity even => root pair canonical is {0,1} + baseShift
//   if subtree parity odd  => root pair canonical is {1,3} + baseShift
// For top-level call, parentVertex = -1 and baseShift is ignored as a canonical constraint.
void assignC(int cid, int parentVertex, long long baseShift) {
    const auto &cyc = cycles[cid];
    int k = (int)cyc.verts.size();

    // Build needed differences d[i] at each cycle vertex v[i]
    vector<int> d(k, 1);
    int rootIdx = -1;
    for (int i = 0; i < k; i++) if (cyc.verts[i] == parentVertex) rootIdx = i;

    int subtreeParity = parC(cid, parentVertex);

    for (int i = 0; i < k; i++) {
        int v = cyc.verts[i];
        if (v == parentVertex) {
            if (parentVertex == -1) {
                d[i] = 1 + parV(v, cid); // top-level: complete at all vertices
            } else {
                // root vertex has no descendant component in this rooted subtree (parV(root,cid)=0 here by tree structure)
                // Need root pair diff = 1 if subtreeParity=0 else 2
                d[i] = (subtreeParity == 0 ? 1 : 2);
            }
        } else {
            d[i] = 1 + parV(v, cid); // 1 if child component full, 2 if defect
        }
    }

    vector<int> sign;
    if (!chooseSigns(d, sign)) {
        ok = false;
        return;
    }

    // F[i] = sign[i] * d[i], and e[i]-e[i-1] = F[i] (vertex v[i] between edges e[i-1], e[i])
    vector<long long> e(k, 0);
    for (int i = 1; i < k; i++) e[i] = e[i - 1] + (long long)sign[i] * d[i];
    long long need0 = (long long)sign[0] * d[0];
    if (0LL - e[k - 1] != need0) {
        ok = false;
        return;
    }

    long long delta = 0;
    if (parentVertex != -1) {
        // normalize root pair to canonical + baseShift
        int i = rootIdx;
        long long x = e[(i - 1 + k) % k], y = e[i];
        long long mn = min(x, y);
        long long canonMin = (subtreeParity == 0 ? 0LL : 1LL);
        delta = baseShift + canonMin - mn;
    } else {
        delta = 0;
    }

    // assign cycle edges
    for (int i = 0; i < k; i++) {
        ansLabel[cyc.eids[i]] = e[i] + delta;
    }

    // assign descendants at non-root vertices (or all vertices if top)
    for (int i = 0; i < k; i++) {
        int v = cyc.verts[i];
        if (v == parentVertex && parentVertex != -1) continue; // root side: no descendants in this subtree
        long long a = e[(i - 1 + k) % k] + delta;
        long long b = e[i] + delta;
        assignV(v, cid, a, b);
        if (!ok) return;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    edges.resize(m);
    g.assign(n + 1, {});
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }

    parentV.assign(n + 1, -1);
    parentE.assign(n + 1, -1);
    depthD.assign(n + 1, 0);
    vis.assign(n + 1, 0);
    edgeCycle.assign(m, -1);

    dfs_cycles(1, -1);

    if (!ok) {
        cout << "NO\n";
        return 0;
    }

    // Every edge must belong to exactly one cycle (no bridges in cactus)
    for (int i = 0; i < m; i++) {
        if (edgeCycle[i] == -1) {
            cout << "NO\n";
            return 0;
        }
    }

    int C = (int)cycles.size();
    vertexCycles.assign(n + 1, {});
    for (int cid = 0; cid < C; cid++) {
        for (int v : cycles[cid].verts) {
            vertexCycles[v].push_back(cid);
        }
    }

    // Parity check (Type 1/2)
    int rootCycle = 0;
    int totalParity = parC(rootCycle, -1);

    // If odd number of odd cycles -> impossible
    if (totalParity != 0) {
        cout << "NO\n";
        return 0;
    }

    ansLabel.assign(m, INF64);

    assignC(rootCycle, -1, 0);

    if (!ok) {
        cout << "NO\n";
        return 0;
    }

    // Ensure all edges got labels
    for (int i = 0; i < m; i++) {
        if (ansLabel[i] == INF64) {
            cout << "NO\n";
            return 0;
        }
    }

    // Make labels positive
    long long mn = ansLabel[0], mx = ansLabel[0];
    for (int i = 0; i < m; i++) {
        mn = min(mn, ansLabel[i]);
        mx = max(mx, ansLabel[i]);
    }
    long long shift = 1 - mn;
    for (int i = 0; i < m; i++) ansLabel[i] += shift;
    mx += shift;

    cout << "YES\n";
    cout << mx << '\n';
    for (int i = 0; i < m; i++) {
        cout << ansLabel[i] << (i + 1 == m ? '\n' : ' ');
    }

    return 0;
}