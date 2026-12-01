#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    static int up[19][100005];
    static int depthArr[100005];
    static int parentArr[100005];
    static bool active[100005];
    int T;
    if (!(cin >> T)) {
        return 0;
    }
    while (T--) {
        fill(&up[0][0], &up[0][0] + 19 * 100005, 0);
        fill(depthArr, depthArr + 100005, -1);
        fill(parentArr, parentArr + 100005, 0);
        fill(active, active + 100005, false);
        int P;
        cin >> P;
        vector<int> nodes;
        nodes.reserve(P);
        for (int i = 0; i < P; i++) {
            int X, Y;
            cin >> X >> Y;
            parentArr[X] = Y;
            active[X] = true;
            nodes.push_back(X);
        }
        for (size_t i = 0; i < nodes.size(); i++) {
            int x = nodes[i];
            up[0][x] = parentArr[x];
        }
        for (int j = 1; j < 19; j++) {
            for (size_t i = 0; i < nodes.size(); i++) {
                int x = nodes[i];
                up[j][x] = up[j - 1][up[j - 1][x]];
            }
        }
        for (size_t i = 0; i < nodes.size(); i++) {
            int x = nodes[i];
            vector<int> path;
            int cur = x;
            while (cur != 0 && depthArr[cur] == -1) {
                path.push_back(cur);
                cur = parentArr[cur];
            }
            int d = (cur == 0) ? -1 : depthArr[cur];
            for (int j = (int)path.size() - 1; j >= 0; j--) {
                d++;
                depthArr[path[j]] = d;
            }
        }
        int Q;
        cin >> Q;
        for (int i = 0; i < Q; i++) {
            int type;
            cin >> type;
            if (type == 0) {
                int Y, X;
                cin >> Y >> X;
                parentArr[X] = Y;
                active[X] = true;
                depthArr[X] = depthArr[Y] + 1;
                up[0][X] = Y;
                for (int j = 1; j < 19; j++) {
                    up[j][X] = up[j - 1][up[j - 1][X]];
                }
            } else if (type == 1) {
                int X;
                cin >> X;
                active[X] = false;
            } else {
                int X, K;
                cin >> X >> K;
                if (!active[X] || K > depthArr[X]) {
                    cout << 0 << '\n';
                } else {
                    int cur = X;
                    int bit = 0;
                    while (K > 0) {
                        if (K & 1) {
                            cur = up[bit][cur];
                        }
                        K >>= 1;
                        bit++;
                    }
                    cout << cur << '\n';
                }
            }
        }
    }   
    return 0;
}
