#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'treeCoordinates' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY edges
 *  3. 2D_INTEGER_ARRAY points
 */

int treeCoordinates(int n, vector<vector<int>> edges, vector<vector<int>> points) {
    if (n <= 1 || (int)points.size() < 2) {
        return 0;
    }
    vector<vector<int>> adj(n);
    for (int i = 0; i < (int)edges.size(); i++) {
        int u = edges[i][0] - 1;
        int v = edges[i][1] - 1;
        if (u < 0 || u >= n || v < 0 || v >= n) {
            continue;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    struct Pt {
        int x;
        int y;
    };
    vector<Pt> allPts;
    allPts.reserve(points.size());
    for (int i = 0; i < (int)points.size(); i++) {
        Pt pt;
        pt.x = points[i][0] - 1;
        pt.y = points[i][1] - 1;
        allPts.push_back(pt);
    }
    int LOG = 1;
    while ((1 << LOG) <= n) {
        LOG++;
    }
    vector<vector<int>> up(LOG, vector<int>(n, 0));
    vector<int> depthArr(n, 0);
    vector<int> tin(n, 0);
    vector<int> tout(n, 0);
    int timer = 0;
    struct Frame {
        int v;
        int p;
        int state;
    };
    vector<Frame> stackF;
    stackF.reserve(2 * n);
    Frame rootFrame;
    rootFrame.v = 0;
    rootFrame.p = -1;
    rootFrame.state = 0;
    stackF.push_back(rootFrame);
    up[0][0] = 0;
    depthArr[0] = 0;
    while (!stackF.empty()) {
        Frame fr = stackF.back();
        stackF.pop_back();
        int v = fr.v;
        int p = fr.p;
        if (fr.state == 0) {
            tin[v] = timer++;
            Frame exitFrame;
            exitFrame.v = v;
            exitFrame.p = p;
            exitFrame.state = 1;
            stackF.push_back(exitFrame);
            for (int i = (int)adj[v].size() - 1; i >= 0; i--) {
                int nb = adj[v][i];
                if (nb == p) {
                    continue;
                }
                depthArr[nb] = depthArr[v] + 1;
                up[0][nb] = v;
                Frame childFrame;
                childFrame.v = nb;
                childFrame.p = v;
                childFrame.state = 0;
                stackF.push_back(childFrame);
            }
        } else {
            tout[v] = timer++;
        }
    }
    for (int k = 1; k < LOG; k++) {
        for (int v = 0; v < n; v++) {
            up[k][v] = up[k - 1][up[k - 1][v]];
        }
    }
    auto lca = [&](int u, int v) {
        if (depthArr[u] < depthArr[v]) {
            int tmp = u;
            u = v;
            v = tmp;
        }
        int diff = depthArr[u] - depthArr[v];
        for (int k = LOG - 1; k >= 0; k--) {
            if (diff & (1 << k)) {
                u = up[k][u];
            }
        }
        if (u == v) {
            return u;
        }
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }
        return up[0][u];
    };
    auto isAncestor = [&](int u, int v) {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    };
    sort(allPts.begin(), allPts.end(), [&](const Pt &A, const Pt &B) {
        return tin[A.y] < tin[B.y];
    });
    struct FItem {
        int v;
        int p;
        int d;
    };
    auto farthestNode = [&](int src, int &outNode, int &outDist) {
        outNode = src;
        outDist = 0;
        vector<FItem> st;
        st.reserve(n);
        FItem firstItem;
        firstItem.v = src;
        firstItem.p = -1;
        firstItem.d = 0;
        st.push_back(firstItem);
        while (!st.empty()) {
            FItem it = st.back();
            st.pop_back();
            if (it.d > outDist) {
                outDist = it.d;
                outNode = it.v;
            }
            for (int i = 0; i < (int)adj[it.v].size(); i++) {
                int nb = adj[it.v][i];
                if (nb == it.p) {
                    continue;
                }
                FItem nextItem;
                nextItem.v = nb;
                nextItem.p = it.v;
                nextItem.d = it.d + 1;
                st.push_back(nextItem);
            }
        }
    };
    int nodeA = 0;
    int distA = 0;
    int nodeB = 0;
    int distB = 0;
    farthestNode(0, nodeA, distA);
    farthestNode(nodeA, nodeB, distB);
    long long maxPossible = 2LL * distB;
    vector<char> dead(n, 0);
    vector<int> subSize(n, 0);
    vector<int> parentTmp(n, -1);
    vector<int> compGroup(n, -1);
    vector<int> distXarr(n, 0);
    vector<int> idxMap(n, -1);
    long long answer = 0;
    struct Cand {
        int val;
        int group;
    };
    struct DownInfo {
        int cnt;
        Cand c[2];
    };
    auto mergeDown = [&](DownInfo &info, Cand cand) {
        for (int i = 0; i < info.cnt; i++) {
            if (info.c[i].group == cand.group) {
                if (cand.val > info.c[i].val) {
                    info.c[i].val = cand.val;
                }
                return;
            }
        }
        if (info.cnt < 2) {
            info.c[info.cnt] = cand;
            info.cnt++;
            return;
        }
        int minIdx = 0;
        if (info.c[1].val < info.c[0].val) {
            minIdx = 1;
        }
        if (cand.val > info.c[minIdx].val) {
            info.c[minIdx] = cand;
        }
    };
    struct CPt {
        int y;
        int a;
        int group;
    };
    struct VEdge {
        int to;
        int w;
        int next;
    };
    auto computeCross = [&](vector<CPt> &cpts) {
        if ((int)cpts.size() < 2 || answer >= maxPossible) {
            return;
        }
        vector<int> ys;
        ys.reserve(cpts.size());
        for (int i = 0; i < (int)cpts.size(); i++) {
            int y = cpts[i].y;
            if (ys.empty() || ys.back() != y) {
                ys.push_back(y);
            }
        }
        vector<int> vnodes = ys;
        vnodes.reserve(2 * ys.size());
        for (int i = 0; i + 1 < (int)ys.size(); i++) {
            int w = lca(ys[i], ys[i + 1]);
            vnodes.push_back(w);
        }
        sort(vnodes.begin(), vnodes.end(), [&](int u, int v) {
            return tin[u] < tin[v];
        });
        vnodes.erase(unique(vnodes.begin(), vnodes.end()), vnodes.end());
        int vn = (int)vnodes.size();
        for (int i = 0; i < vn; i++) {
            idxMap[vnodes[i]] = i;
        }
        vector<int> head(vn, -1);
        vector<VEdge> vedges;
        vedges.reserve(vn);
        vector<int> stackV;
        stackV.reserve(vn);
        for (int i = 0; i < vn; i++) {
            int v = vnodes[i];
            while (!stackV.empty() && !isAncestor(stackV.back(), v)) {
                stackV.pop_back();
            }
            if (!stackV.empty()) {
                int p = stackV.back();
                int from = idxMap[p];
                int to = idxMap[v];
                VEdge edge;
                edge.to = to;
                edge.w = depthArr[v] - depthArr[p];
                edge.next = head[from];
                head[from] = (int)vedges.size();
                vedges.push_back(edge);
            }
            stackV.push_back(v);
        }
        vector<DownInfo> down(vn);
        for (int i = 0; i < vn; i++) {
            down[i].cnt = 0;
        }
        for (int i = 0; i < (int)cpts.size(); i++) {
            int id = idxMap[cpts[i].y];
            Cand cand;
            cand.val = cpts[i].a;
            cand.group = cpts[i].group;
            mergeDown(down[id], cand);
        }
        for (int i = 0; i < vn; i++) {
            if (down[i].cnt == 2) {
                long long sum = (long long)down[i].c[0].val + down[i].c[1].val;
                if (sum > answer) {
                    answer = sum;
                }
            }
        }
        vector<int> order;
        order.reserve(vn);
        vector<int> stackO;
        stackO.reserve(vn);
        stackO.push_back(0);
        while (!stackO.empty()) {
            int id = stackO.back();
            stackO.pop_back();
            order.push_back(id);
            for (int e = head[id]; e != -1; e = vedges[e].next) {
                stackO.push_back(vedges[e].to);
            }
        }
        for (int oi = (int)order.size() - 1; oi >= 0; oi--) {
            int id = order[oi];
            for (int e = head[id]; e != -1; e = vedges[e].next) {
                int childId = vedges[e].to;
                int w = vedges[e].w;
                for (int a = 0; a < down[childId].cnt; a++) {
                    int valChild = down[childId].c[a].val + w;
                    for (int b = 0; b < down[id].cnt; b++) {
                        if (down[childId].c[a].group != down[id].c[b].group) {
                            long long sum = (long long)valChild + down[id].c[b].val;
                            if (sum > answer) {
                                answer = sum;
                            }
                        }
                    }
                }
                for (int a = 0; a < down[childId].cnt; a++) {
                    Cand cand;
                    cand.val = down[childId].c[a].val + w;
                    cand.group = down[childId].c[a].group;
                    mergeDown(down[id], cand);
                }
            }
            if (answer >= maxPossible) {
                break;
            }
        }
        for (int i = 0; i < vn; i++) {
            idxMap[vnodes[i]] = -1;
        }
    };
    struct Task {
        int entry;
        vector<Pt> pts;
    };
    vector<Task> work;
    Task firstTask;
    firstTask.entry = 0;
    firstTask.pts = allPts;
    work.push_back(firstTask);
    vector<int> compNodes;
    vector<int> stack2;
    struct Item {
        int v;
        int p;
        int d;
    };
    vector<Item> groupStack;
    groupStack.reserve(1024);
    while (!work.empty() && answer < maxPossible) {
        Task task = work.back();
        work.pop_back();
        if ((int)task.pts.size() < 2) {
            continue;
        }
        compNodes.clear();
        stack2.clear();
        stack2.push_back(task.entry);
        parentTmp[task.entry] = -1;
        while (!stack2.empty()) {
            int v = stack2.back();
            stack2.pop_back();
            compNodes.push_back(v);
            for (int i = 0; i < (int)adj[v].size(); i++) {
                int nb = adj[v][i];
                if (dead[nb] || nb == parentTmp[v]) {
                    continue;
                }
                parentTmp[nb] = v;
                stack2.push_back(nb);
            }
        }
        for (int i = (int)compNodes.size() - 1; i >= 0; i--) {
            int v = compNodes[i];
            subSize[v] = 1;
            for (int j = 0; j < (int)adj[v].size(); j++) {
                int nb = adj[v][j];
                if (!dead[nb] && nb != parentTmp[v]) {
                    subSize[v] += subSize[nb];
                }
            }
        }
        int total = (int)compNodes.size();
        int centroid = task.entry;
        for (int i = 0; i < total; i++) {
            int v = compNodes[i];
            int mx = total - subSize[v];
            for (int j = 0; j < (int)adj[v].size(); j++) {
                int nb = adj[v][j];
                if (!dead[nb] && nb != parentTmp[v]) {
                    if (subSize[nb] > mx) {
                        mx = subSize[nb];
                    }
                }
            }
            if (mx <= total / 2) {
                centroid = v;
                break;
            }
        }
        int c = centroid;
        compGroup[c] = 0;
        distXarr[c] = 0;
        struct NeighInfo {
            int nb;
            int gid;
        };
        vector<NeighInfo> neighInfos;
        int gidCounter = 0;
        for (int i = 0; i < (int)adj[c].size(); i++) {
            int nb = adj[c][i];
            if (dead[nb]) {
                continue;
            }
            gidCounter++;
            NeighInfo info;
            info.nb = nb;
            info.gid = gidCounter;
            neighInfos.push_back(info);
            groupStack.clear();
            Item firstItem;
            firstItem.v = nb;
            firstItem.p = c;
            firstItem.d = 1;
            groupStack.push_back(firstItem);
            while (!groupStack.empty()) {
                Item it = groupStack.back();
                groupStack.pop_back();
                compGroup[it.v] = gidCounter;
                distXarr[it.v] = it.d;
                for (int j = 0; j < (int)adj[it.v].size(); j++) {
                    int nb2 = adj[it.v][j];
                    if (dead[nb2] || nb2 == it.p) {
                        continue;
                    }
                    Item nextItem;
                    nextItem.v = nb2;
                    nextItem.p = it.v;
                    nextItem.d = it.d + 1;
                    groupStack.push_back(nextItem);
                }
            }
        }
        vector<CPt> cpts;
        cpts.reserve(task.pts.size());
        for (int i = 0; i < (int)task.pts.size(); i++) {
            int g = compGroup[task.pts[i].x];
            int a = distXarr[task.pts[i].x];
            int groupId = g;
            if (g == 0) {
                groupId = 1000000 + i;
            }
            CPt cp;
            cp.y = task.pts[i].y;
            cp.a = a;
            cp.group = groupId;
            cpts.push_back(cp);
        }
        computeCross(cpts);
        dead[c] = 1;
        if (answer >= maxPossible) {
            break;
        }
        vector<vector<Pt>> subPtsList(neighInfos.size());
        for (int i = 0; i < (int)task.pts.size(); i++) {
            int g = compGroup[task.pts[i].x];
            if (g > 0) {
                subPtsList[g - 1].push_back(task.pts[i]);
            }
        }
        for (int i = 0; i < (int)neighInfos.size(); i++) {
            if ((int)subPtsList[i].size() >= 2) {
                Task nextTask;
                nextTask.entry = neighInfos[i].nb;
                nextTask.pts = subPtsList[i];
                work.push_back(nextTask);
            }
        }
    }
    return (int)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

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

    vector<vector<int>> points(m);

    for (int i = 0; i < m; i++) {
        points[i].resize(2);

        string points_row_temp_temp;
        getline(cin, points_row_temp_temp);

        vector<string> points_row_temp = split(rtrim(points_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int points_row_item = stoi(points_row_temp[j]);

            points[i][j] = points_row_item;
        }
    }

    int result = treeCoordinates(n, edges, points);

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
