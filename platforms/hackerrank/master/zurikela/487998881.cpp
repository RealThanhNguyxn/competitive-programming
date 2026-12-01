#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q;
    if (!(cin >> Q)) {
        return 0;
    }
    int maxSets = Q + 5;
    vector<vector<int>> children(maxSets);
    vector<vector<int>> badj(maxSets);
    vector<long long> weightA(maxSets, 0);
    vector<int> parentSet(maxSets, 0);
    vector<int> compRep(maxSets, 0);
    vector<vector<int>> compMembers(maxSets);
    int setCount = 0;
    for (int i = 0; i < Q; i++) {
        char op;
        cin >> op;
        if (op == 'A') {
            int x;
            cin >> x;
            setCount++;
            weightA[setCount] = x;
            compRep[setCount] = setCount;
            compMembers[setCount].push_back(setCount);
        } else if (op == 'B') {
            int x, y;
            cin >> x >> y;
            badj[x].push_back(y);
            badj[y].push_back(x);
            int rx = compRep[x];
            int ry = compRep[y];
            if (rx != ry) {
                if (compMembers[rx].size() < compMembers[ry].size()) {
                    swap(rx, ry);
                }
                for (int m : compMembers[ry]) {
                    compMembers[rx].push_back(m);
                    compRep[m] = rx;
                }
                compMembers[ry].clear();
            }
        } else if (op == 'C') {
            int x;
            cin >> x;
            int r = compRep[x];
            setCount++;
            int z = setCount;
            children[z] = compMembers[r];
            for (int m : compMembers[r]) {
                parentSet[m] = z;
            }
            compMembers[r].clear();
            compMembers[r].push_back(z);
            compRep[z] = r;
        }
    }
    vector<int> mark(maxSets, 0);
    vector<char> seen(maxSets, 0);
    vector<int> parentNode(maxSets, -1);
    vector<long long> dp0arr(maxSets, 0);
    vector<long long> dp1arr(maxSets, 0);
    int curMark = 0;
    auto forestMWIS = [&](const vector<int>& nodes, const vector<long long>& weight) -> long long {
        curMark++;
        for (int v : nodes) {
            mark[v] = curMark;
        }
        long long total = 0;
        vector<int> stack;
        vector<int> order;
        for (int start : nodes) {
            if (seen[start]) {
                continue;
            }
            order.clear();
            stack.clear();
            stack.push_back(start);
            seen[start] = 1;
            parentNode[start] = -1;
            while (!stack.empty()) {
                int v = stack.back();
                stack.pop_back();
                order.push_back(v);
                for (int to : badj[v]) {
                    if (mark[to] != curMark || seen[to]) {
                        continue;
                    }
                    seen[to] = 1;
                    parentNode[to] = v;
                    stack.push_back(to);
                }
            }
            for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
                int v = order[idx];
                long long dp0 = 0;
                long long dp1 = weight[v];
                for (int to : badj[v]) {
                    if (mark[to] != curMark || parentNode[to] != v) {
                        continue;
                    }
                    dp0 += max(dp0arr[to], dp1arr[to]);
                    dp1 += dp0arr[to];
                }
                dp0arr[v] = dp0;
                dp1arr[v] = dp1;
            }
            total += max(dp0arr[start], dp1arr[start]);
        }
        return total;
    };
    vector<long long> F(maxSets, 0);
    for (int s = 1; s <= setCount; s++) {
        if (children[s].empty()) {
            F[s] = weightA[s];
        } else {
            F[s] = forestMWIS(children[s], F);
        }
    }
    vector<int> roots;
    for (int s = 1; s <= setCount; s++) {
        if (parentSet[s] == 0) {
            roots.push_back(s);
        }
    }
    long long answer = forestMWIS(roots, F);
    cout << answer << "\n";   
    return 0;
}
