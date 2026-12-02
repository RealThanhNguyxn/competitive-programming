#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

// Complete the solve function below.
vector<long long> solve(vector<int> c, vector<vector<int>> tree) {
    int n = (int)c.size();
    vector<long long> answer(n, 0);
    if (n == 0) {
        return answer;
    }
    vector<vector<int>> adj(n);
    for (int i = 0; i < (int)tree.size(); i++) {
        if (tree[i].size() >= 2) {
            int u = tree[i][0] - 1;
            int v = tree[i][1] - 1;
            if (u >= 0 && u < n && v >= 0 && v < n) {
                adj[u].push_back(v);
                adj[v].push_back(u);
            }
        }
    }
    vector<int> vals = c;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int D = (int)vals.size();
    vector<int> compC(n);
    for (int i = 0; i < n; i++) {
        compC[i] = (int)(lower_bound(vals.begin(), vals.end(), c[i]) - vals.begin());
    }
    const int LOG = 20;
    vector<vector<int>> up(LOG, vector<int>(n, 0));
    vector<int> par(n, 0);
    vector<int> depth(n, 0);
    vector<int> tin(n, 0);
    vector<int> tout(n, 0);
    vector<int> subSize(n, 1);
    vector<int> preorder;
    preorder.reserve(n);
    int timer = 0;
    vector<int> stackNode;
    vector<int> stackParent;
    vector<int> stackState;
    stackNode.push_back(0);
    stackParent.push_back(0);
    stackState.push_back(0);
    par[0] = 0;
    up[0][0] = 0;
    depth[0] = 0;
    while (!stackNode.empty()) {
        int u = stackNode.back();
        int p = stackParent.back();
        int state = stackState.back();
        stackNode.pop_back();
        stackParent.pop_back();
        stackState.pop_back();
        if (state == 0) {
            tin[u] = timer;
            timer++;
            preorder.push_back(u);
            stackNode.push_back(u);
            stackParent.push_back(p);
            stackState.push_back(1);
            for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                int v = adj[u][i];
                if (v != p) {
                    par[v] = u;
                    depth[v] = depth[u] + 1;
                    up[0][v] = u;
                    stackNode.push_back(v);
                    stackParent.push_back(u);
                    stackState.push_back(0);
                }
            }
        } else {
            tout[u] = timer - 1;
        }
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = preorder[i];
        if (u != 0) {
            subSize[par[u]] += subSize[u];
        }
    }
    for (int k = 1; k < LOG; k++) {
        for (int i = 0; i < n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }
    vector<int> freqColor(D, 0);
    long long sumRoot = 0;
    int curDistinct = 0;
    stackNode.clear();
    stackParent.clear();
    stackState.clear();
    stackNode.push_back(0);
    stackParent.push_back(0);
    stackState.push_back(0);
    while (!stackNode.empty()) {
        int u = stackNode.back();
        int p = stackParent.back();
        int state = stackState.back();
        stackNode.pop_back();
        stackParent.pop_back();
        stackState.pop_back();
        if (state == 0) {
            int col = compC[u];
            freqColor[col]++;
            if (freqColor[col] == 1) {
                curDistinct++;
            }
            sumRoot += curDistinct;
            stackNode.push_back(u);
            stackParent.push_back(p);
            stackState.push_back(1);
            for (int i = (int)adj[u].size() - 1; i >= 0; i--) {
                int v = adj[u][i];
                if (v != p) {
                    stackNode.push_back(v);
                    stackParent.push_back(u);
                    stackState.push_back(0);
                }
            }
        } else {
            int col = compC[u];
            freqColor[col]--;
            if (freqColor[col] == 0) {
                curDistinct--;
            }
        }
    }
    vector<vector<int>> nodesByColor(D);
    for (int i = 0; i < n; i++) {
        nodesByColor[compC[i]].push_back(i);
    }
    vector<int> compForParentColor(n, 0);
    vector<int> compForChildColor(n, 0);
    vector<int> markS(n, 0);
    int curIter = 1;
    auto isAncestor = [&](int u, int v) {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    };
    auto lca = [&](int u, int v) -> int {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        int diff = depth[u] - depth[v];
        for (int k = 0; k < LOG; k++) {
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
    auto getChildOnPath = [&](int anc, int desc) -> int {
        int diff = depth[desc] - depth[anc] - 1;
        int node = desc;
        for (int k = 0; k < LOG; k++) {
            if (diff & (1 << k)) {
                node = up[k][node];
            }
        }
        return node;
    };
    for (int col = 0; col < D; col++) {
        vector<int> S = nodesByColor[col];
        curIter++;
        for (int i = 0; i < (int)S.size(); i++) {
            markS[S[i]] = curIter;
        }
        sort(S.begin(), S.end(), [&](int a, int b) {
            return tin[a] < tin[b];
        });
        vector<int> all;
        all.reserve(2 * S.size());
        for (int i = 0; i < (int)S.size(); i++) {
            all.push_back(S[i]);
        }
        for (int i = 0; i + 1 < (int)S.size(); i++) {
            all.push_back(lca(S[i], S[i + 1]));
        }
        sort(all.begin(), all.end(), [&](int a, int b) {
            return tin[a] < tin[b];
        });
        all.erase(unique(all.begin(), all.end()), all.end());
        int m = (int)all.size();
        unordered_map<int, int> idxMap;
        idxMap.reserve(m * 2);
        for (int i = 0; i < m; i++) {
            idxMap[all[i]] = i;
        }
        vector<vector<int>> vchild(m);
        vector<int> vparent(m, -1);
        vector<int> st;
        for (int i = 0; i < m; i++) {
            while (!st.empty() && !isAncestor(all[st.back()], all[i])) {
                st.pop_back();
            }
            if (!st.empty()) {
                vparent[i] = st.back();
                vchild[st.back()].push_back(i);
            }
            st.push_back(i);
        }
        vector<int> order2;
        order2.reserve(m);
        vector<int> stack2;
        stack2.push_back(0);
        while (!stack2.empty()) {
            int idx = stack2.back();
            stack2.pop_back();
            order2.push_back(idx);
            for (int i = 0; i < (int)vchild[idx].size(); i++) {
                stack2.push_back(vchild[idx][i]);
            }
        }
        vector<int> downComp(m, 0);
        for (int i = (int)order2.size() - 1; i >= 0; i--) {
            int idx = order2[i];
            int x = all[idx];
            if (markS[x] == curIter) {
                downComp[idx] = 0;
            } else {
                long long dc = subSize[x];
                for (int j = 0; j < (int)vchild[idx].size(); j++) {
                    int child = vchild[idx][j];
                    dc -= (subSize[all[child]] - downComp[child]);
                }
                downComp[idx] = (int)dc;
            }
        }
        vector<int> upComp(m, 0);
        vector<int> fullComp(m, 0);
        for (int i = 0; i < (int)order2.size(); i++) {
            int idx = order2[i];
            int x = all[idx];
            if (i == 0) {
                if (markS[x] == curIter) {
                    fullComp[idx] = 0;
                    upComp[idx] = 0;
                } else {
                    upComp[idx] = n - subSize[x];
                    fullComp[idx] = downComp[idx] + upComp[idx];
                }
            }
            for (int j = 0; j < (int)vchild[idx].size(); j++) {
                int child = vchild[idx][j];
                int cx = all[child];
                if (markS[cx] == curIter) {
                    fullComp[child] = 0;
                    upComp[child] = 0;
                } else {
                    if (markS[x] == curIter) {
                        int cop = getChildOnPath(x, cx);
                        upComp[child] = subSize[cop] - subSize[cx];
                    } else {
                        upComp[child] = fullComp[idx] - downComp[child];
                    }
                    fullComp[child] = downComp[child] + upComp[child];
                }
            }
        }
        for (int si = 0; si < (int)S.size(); si++) {
            int s = S[si];
            int sIdx = idxMap[s];
            if (s != 0) {
                int pIdx = vparent[sIdx];
                int comp;
                if (pIdx == -1) {
                    comp = n - subSize[s];
                } else if (markS[all[pIdx]] == curIter) {
                    int cop = getChildOnPath(all[pIdx], s);
                    comp = subSize[cop] - subSize[s];
                } else {
                    comp = fullComp[pIdx];
                }
                compForChildColor[s] = comp;
            }
            for (int ni = 0; ni < (int)adj[s].size(); ni++) {
                int nb = adj[s][ni];
                if (par[nb] != s) {
                    continue;
                }
                int foundChild = -1;
                int lo = 0;
                int hi = (int)vchild[sIdx].size() - 1;
                while (lo <= hi) {
                    int mid = (lo + hi) / 2;
                    int childNode = all[vchild[sIdx][mid]];
                    if (tin[childNode] < tin[nb]) {
                        lo = mid + 1;
                    } else if (tin[childNode] > tout[nb]) {
                        hi = mid - 1;
                    } else {
                        foundChild = vchild[sIdx][mid];
                        break;
                    }
                }
                int comp;
                if (foundChild == -1) {
                    comp = subSize[nb];
                } else {
                    comp = (subSize[nb] - subSize[all[foundChild]]) + downComp[foundChild];
                }
                compForParentColor[nb] = comp;
            }
        }
    }
    answer[0] = sumRoot;
    vector<int> orderR;
    orderR.reserve(n);
    vector<int> stackR;
    stackR.push_back(0);
    while (!stackR.empty()) {
        int u = stackR.back();
        stackR.pop_back();
        orderR.push_back(u);
        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            if (par[v] == u) {
                stackR.push_back(v);
            }
        }
    }
    for (int i = 0; i < (int)orderR.size(); i++) {
        int u = orderR[i];
        for (int j = 0; j < (int)adj[u].size(); j++) {
            int v = adj[u][j];
            if (par[v] == u) {
                answer[v] = answer[u] + (long long)compForChildColor[v] - (long long)compForParentColor[v];
            }
        }
    }
    return answer;}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    int c_count;
    cin >> c_count;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string c_temp_temp;
    getline(cin, c_temp_temp);

    vector<string> c_temp = split_string(c_temp_temp);

    vector<int> c(c_count);
      for (int c_itr = 0; c_itr < c_count; c_itr++) {
          int c_item = stoi(c_temp[c_itr]);

          c[c_itr] = c_item;
      }

      vector<vector<int>> tree(c_count-1);
      for (int tree_row_itr = 0; tree_row_itr < c_count-1; tree_row_itr++) {
          tree[tree_row_itr].resize(2);        for (int tree_column_itr = 0; tree_column_itr < 2; tree_column_itr++) {
            cin >> tree[tree_row_itr][tree_column_itr];
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    vector<long long> result = solve(c, tree);    for (int result_itr = 0; result_itr < result.size(); result_itr++) {
        fout << result[result_itr];

        if (result_itr != result.size() - 1) {
            fout << "\n";
        }
    }

    fout << "\n";

    fout.close();

    return 0;
}

vector<string> split_string(string input_string) {
    string::iterator new_end = unique(input_string.begin(), input_string.end(), [] (const char &x, const char &y) {
        return x == y and x == ' ';
    });

    input_string.erase(new_end, input_string.end());

    while (input_string[input_string.length() - 1] == ' ') {
        input_string.pop_back();
    }

    vector<string> splits;
    char delimiter = ' ';

    size_t i = 0;
    size_t pos = input_string.find(delimiter);

    while (pos != string::npos) {
        splits.push_back(input_string.substr(i, pos - i));

        i = pos + 1;
        pos = input_string.find(delimiter, i);
    }

    splits.push_back(input_string.substr(i, min(pos, input_string.length()) - i + 1));

    return splits;
}
