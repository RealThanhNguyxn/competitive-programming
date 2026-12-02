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
 *  1. 2D_INTEGER_ARRAY roads
 *  2. 2D_INTEGER_ARRAY tickets
 */

long long solve(vector<vector<int>> roads, vector<vector<int>> tickets) {
    int n = (int)roads.size() + 1;
    if (n <= 1) {
        return 0;
    }
    struct Edge {
        int to;
        long long w;
    };
    vector<vector<Edge>> tree(n + 1);
    for (int i = 0; i < (int)roads.size(); i++) {
        int u = roads[i][0];
        int v = roads[i][1];
        long long w = roads[i][2];
        tree[u].push_back({v, w});
        tree[v].push_back({u, w});
    }
    struct TicketEdge {
        int to;
        long long c;
    };
    vector<vector<TicketEdge>> ticketAdj(n + 1);
    for (int i = 0; i < (int)tickets.size(); i++) {
        int u = tickets[i][0];
        int v = tickets[i][1];
        long long c = tickets[i][2];
        if (u == v) {
            ticketAdj[u].push_back({v, c});
        } else {
            ticketAdj[u].push_back({v, c});
            ticketAdj[v].push_back({u, c});
        }
    }
    const long long NEG_INF = (long long)-4000000000000000000LL;
    vector<int> subSize(n + 1, 0);
    vector<int> parentArr(n + 1, -1);
    vector<char> removed(n + 1, 0);
    vector<int> tin(n + 1, 0);
    vector<int> tout(n + 1, 0);
    vector<int> colorArr(n + 1, -1);
    vector<int> parCent(n + 1, -1);
    vector<long long> downVal(n + 1, 0);
    vector<long long> edgeToParent(n + 1, 0);
    vector<char> inComp(n + 1, 0);
    long long answer = 0;
    struct SegTree {
        int n;
        long long* mxDown;
        long long* mxActive;
        long long* lazy;
        char* active;
        const long long NEG = (long long)-4000000000000000000LL;
        SegTree() {
            n = 0;
            mxDown = nullptr;
            mxActive = nullptr;
            lazy = nullptr;
            active = nullptr;
        }
        void build(int node, int l, int r, long long* downByTin) {
            lazy[node] = 0;
            active[node] = 0;
            mxActive[node] = NEG;
            if (l == r) {
                mxDown[node] = downByTin[l];
                return;
            }
            int mid = (l + r) / 2;
            build(node * 2, l, mid, downByTin);
            build(node * 2 + 1, mid + 1, r, downByTin);
            mxDown[node] = mxDown[node * 2] > mxDown[node * 2 + 1] ? mxDown[node * 2] : mxDown[node * 2 + 1];
        }
        void initBuild(int n_, long long* mxDown_, long long* mxActive_, long long* lazy_, char* active_, long long* downByTin) {
            n = n_;
            mxDown = mxDown_;
            mxActive = mxActive_;
            lazy = lazy_;
            active = active_;
            if (n > 0) {
                build(1, 0, n - 1, downByTin);
            }
        }
        void applyAdd(int node, long long val) {
            lazy[node] += val;
            if (mxActive[node] != NEG) {
                mxActive[node] += val;
            }
        }
        void push(int node) {
            if (lazy[node] != 0) {
                applyAdd(node * 2, lazy[node]);
                applyAdd(node * 2 + 1, lazy[node]);
                lazy[node] = 0;
            }
            if (active[node]) {
                if (!active[node * 2]) {
                    active[node * 2] = 1;
                    mxActive[node * 2] = mxDown[node * 2] + lazy[node * 2];
                }
                if (!active[node * 2 + 1]) {
                    active[node * 2 + 1] = 1;
                    mxActive[node * 2 + 1] = mxDown[node * 2 + 1] + lazy[node * 2 + 1];
                }
            }
        }
        void rangeAdd(int node, int l, int r, int ql, int qr, long long val) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                applyAdd(node, val);
                return;
            }
            push(node);
            int mid = (l + r) / 2;
            rangeAdd(node * 2, l, mid, ql, qr, val);
            rangeAdd(node * 2 + 1, mid + 1, r, ql, qr, val);
            mxActive[node] = mxActive[node * 2] > mxActive[node * 2 + 1] ? mxActive[node * 2] : mxActive[node * 2 + 1];
            active[node] = active[node * 2] && active[node * 2 + 1] ? 1 : 0;
        }
        void rangeAdd(int l, int r, long long val) {
            if (l > r) {
                return;
            }
            if (n == 0) {
                return;
            }
            rangeAdd(1, 0, n - 1, l, r, val);
        }
        void rangeActivate(int node, int l, int r, int ql, int qr) {
            if (qr < l || r < ql) {
                return;
            }
            if (ql <= l && r <= qr) {
                active[node] = 1;
                mxActive[node] = mxDown[node] + lazy[node];
                return;
            }
            push(node);
            int mid = (l + r) / 2;
            rangeActivate(node * 2, l, mid, ql, qr);
            rangeActivate(node * 2 + 1, mid + 1, r, ql, qr);
            mxActive[node] = mxActive[node * 2] > mxActive[node * 2 + 1] ? mxActive[node * 2] : mxActive[node * 2 + 1];
            active[node] = active[node * 2] && active[node * 2 + 1] ? 1 : 0;
        }
        void rangeActivate(int l, int r) {
            if (l > r) {
                return;
            }
            if (n == 0) {
                return;
            }
            rangeActivate(1, 0, n - 1, l, r);
        }
        long long globalMax() {
            if (n == 0) {
                return NEG;
            }
            return mxActive[1];
        }
    };
    vector<long long> segMxDown(4 * n + 4, NEG_INF);
    vector<long long> segMxActive(4 * n + 4, NEG_INF);
    vector<long long> segLazy(4 * n + 4, 0);
    vector<char> segActive(4 * n + 4, 0);
    vector<long long> downByTin(n, 0);
    SegTree seg;
    struct FrameTin {
        int u;
        int parent;
        int color;
        long long edgeW;
        int state;
    };
    vector<int> compNodes;
    compNodes.reserve(n);
    vector<int> stackNodes;
    stackNodes.reserve(n);
    vector<int> order;
    order.reserve(n);
    vector<pair<int, int>> childRoots;
    childRoots.reserve(64);
    vector<pair<int, int>> stack2;
    stack2.reserve(n);
    vector<FrameTin> stackTin;
    stackTin.reserve(n);
    vector<int> decompStack;
    decompStack.reserve(n);
    decompStack.push_back(1);
    while (!decompStack.empty()) {
        int entry = decompStack.back();
        decompStack.pop_back();
        compNodes.clear();
        stackNodes.clear();
        stackNodes.push_back(entry);
        parentArr[entry] = -1;
        while (!stackNodes.empty()) {
            int u = stackNodes.back();
            stackNodes.pop_back();
            compNodes.push_back(u);
            for (int i = 0; i < (int)tree[u].size(); i++) {
                int v = tree[u][i].to;
                if (removed[v]) {
                    continue;
                }
                if (v == parentArr[u]) {
                    continue;
                }
                parentArr[v] = u;
                stackNodes.push_back(v);
            }
        }
        for (int i = (int)compNodes.size() - 1; i >= 0; i--) {
            int u = compNodes[i];
            subSize[u] = 1;
            for (int j = 0; j < (int)tree[u].size(); j++) {
                int v = tree[u][j].to;
                if (removed[v]) {
                    continue;
                }
                if (v == parentArr[u]) {
                    continue;
                }
                subSize[u] += subSize[v];
            }
        }
        int total = (int)compNodes.size();
        int centroid = entry;
        for (int i = 0; i < (int)compNodes.size(); i++) {
            int u = compNodes[i];
            int maxPart = total - subSize[u];
            for (int j = 0; j < (int)tree[u].size(); j++) {
                int v = tree[u][j].to;
                if (removed[v]) {
                    continue;
                }
                if (v == parentArr[u]) {
                    continue;
                }
                if (subSize[v] > maxPart) {
                    maxPart = subSize[v];
                }
            }
            if (maxPart <= total / 2) {
                centroid = u;
                break;
            }
        }
        int c = centroid;
        order.clear();
        childRoots.clear();
        stackTin.clear();
        int timer = 0;
        stackTin.push_back({c, -1, -1, 0, 0});
        while (!stackTin.empty()) {
            FrameTin fr = stackTin.back();
            stackTin.pop_back();
            int u = fr.u;
            if (fr.state == 0) {
                tin[u] = timer;
                timer++;
                inComp[u] = 1;
                colorArr[u] = fr.color;
                parCent[u] = fr.parent;
                edgeToParent[u] = fr.edgeW;
                order.push_back(u);
                stackTin.push_back({u, fr.parent, fr.color, fr.edgeW, 1});
                for (int i = (int)tree[u].size() - 1; i >= 0; i--) {
                    int v = tree[u][i].to;
                    long long w = tree[u][i].w;
                    if (removed[v]) {
                        continue;
                    }
                    if (v == fr.parent) {
                        continue;
                    }
                    int childColor = fr.color;
                    if (u == c) {
                        childColor = (int)childRoots.size();
                        childRoots.push_back(make_pair(v, childColor));
                    }
                    stackTin.push_back({v, u, childColor, w, 0});
                }
            } else {
                tout[u] = timer - 1;
            }
        }
        downVal[c] = 0;
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            if (u == c) {
                continue;
            }
            long long sum = 0;
            for (int j = 0; j < (int)ticketAdj[u].size(); j++) {
                int q = ticketAdj[u][j].to;
                long long cost = ticketAdj[u][j].c;
                if (!inComp[q]) {
                    continue;
                }
                if (tin[q] <= tin[u] && tin[u] <= tout[q]) {
                    sum += cost;
                }
            }
            downVal[u] = downVal[parCent[u]] - edgeToParent[u] + sum;
            if (downVal[u] > answer) {
                answer = downVal[u];
            }
        }
        int compSize = (int)order.size();
        if ((int)childRoots.size() >= 2) {
            for (int pos = 0; pos < compSize; pos++) {
                downByTin[pos] = downVal[order[pos]];
            }
            seg.initBuild(compSize, segMxDown.data(), segMxActive.data(), segLazy.data(), segActive.data(), downByTin.data());
            for (int idx = 0; idx < (int)childRoots.size(); idx++) {
                int rootNode = childRoots[idx].first;
                int colIdx = childRoots[idx].second;
                if (idx == 0) {
                    seg.rangeActivate(tin[rootNode], tout[rootNode]);
                    continue;
                }
                stack2.clear();
                stack2.push_back(make_pair(rootNode, 0));
                while (!stack2.empty()) {
                    pair<int, int> cur = stack2.back();
                    stack2.pop_back();
                    int u = cur.first;
                    int visited = cur.second;
                    if (visited == 0) {
                        for (int j = 0; j < (int)ticketAdj[u].size(); j++) {
                            int p = ticketAdj[u][j].to;
                            long long cost = ticketAdj[u][j].c;
                            if (!inComp[p]) {
                                continue;
                            }
                            if (colorArr[p] < 0) {
                                continue;
                            }
                            if (colorArr[p] >= colIdx) {
                                continue;
                            }
                            seg.rangeAdd(tin[p], tout[p], cost);
                        }
                        long long best = seg.globalMax();
                        if (best > NEG_INF / 2) {
                            long long cand = downVal[u] + best;
                            if (cand > answer) {
                                answer = cand;
                            }
                        }
                        stack2.push_back(make_pair(u, 1));
                        for (int i = (int)tree[u].size() - 1; i >= 0; i--) {
                            int v = tree[u][i].to;
                            if (removed[v]) {
                                continue;
                            }
                            if (v == parCent[u]) {
                                continue;
                            }
                            if (!inComp[v]) {
                                continue;
                            }
                            stack2.push_back(make_pair(v, 0));
                        }
                    } else {
                        for (int j = 0; j < (int)ticketAdj[u].size(); j++) {
                            int p = ticketAdj[u][j].to;
                            long long cost = ticketAdj[u][j].c;
                            if (!inComp[p]) {
                                continue;
                            }
                            if (colorArr[p] < 0) {
                                continue;
                            }
                            if (colorArr[p] >= colIdx) {
                                continue;
                            }
                            seg.rangeAdd(tin[p], tout[p], -cost);
                        }
                    }
                }
                seg.rangeActivate(tin[rootNode], tout[rootNode]);
            }
        }
        for (int i = 0; i < (int)order.size(); i++) {
            inComp[order[i]] = 0;
        }
        removed[c] = 1;
        for (int i = 0; i < (int)tree[c].size(); i++) {
            int v = tree[c][i].to;
            if (!removed[v]) {
                decompStack.push_back(v);
            }
        }
    }
    return answer;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> roads(n - 1);

    for (int i = 0; i < n - 1; i++) {
        roads[i].resize(3);

        string roads_row_temp_temp;
        getline(cin, roads_row_temp_temp);

        vector<string> roads_row_temp = split(rtrim(roads_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int roads_row_item = stoi(roads_row_temp[j]);

            roads[i][j] = roads_row_item;
        }
    }

    string m_temp;
    getline(cin, m_temp);

    int m = stoi(ltrim(rtrim(m_temp)));

    vector<vector<int>> tickets(m);

    for (int i = 0; i < m; i++) {
        tickets[i].resize(3);

        string tickets_row_temp_temp;
        getline(cin, tickets_row_temp_temp);

        vector<string> tickets_row_temp = split(rtrim(tickets_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int tickets_row_item = stoi(tickets_row_temp[j]);

            tickets[i][j] = tickets_row_item;
        }
    }

    long long result = solve(roads, tickets);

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
