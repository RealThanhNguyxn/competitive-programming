#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    int q;
    if (!(cin >> n >> q)) {
        return 0;
    }
    vector<int> parent(n + 1);
    vector<int> compSize(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }
    auto findRoot = [&](int x) -> int {
        int root = x;
        while (parent[root] != root) {
            root = parent[root];
        }
        while (parent[x] != x) {
            int nxt = parent[x];
            parent[x] = root;
            x = nxt;
        }
        return root;
    };
    for (int i = 0; i < q; i++) {
        char type;
        cin >> type;
        if (type == 'M') {
            int a;
            int b;
            cin >> a >> b;
            int ra = findRoot(a);
            int rb = findRoot(b);
            if (ra != rb) {
                if (compSize[ra] < compSize[rb]) {
                    int tmp = ra;
                    ra = rb;
                    rb = tmp;
                }
                parent[rb] = ra;
                compSize[ra] += compSize[rb];
            }
        } else if (type == 'Q') {
            int a;
            cin >> a;
            int ra = findRoot(a);
            cout << compSize[ra] << "\n";
        }
    }   
    return 0;
}
