#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) {
        return 0;
    }
    vector<int> parent(N + 1);
    vector<int> compSize(N + 1, 1);
    for (int i = 1; i <= N; i++) {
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
    for (int i = 0; i < N - 1; i++) {
        int u;
        int v;
        char c;
        cin >> u >> v >> c;
        if (c == 'b') {
            int ru = findRoot(u);
            int rv = findRoot(v);
            if (ru != rv) {
                if (compSize[ru] < compSize[rv]) {
                    int tmp = ru;
                    ru = rv;
                    rv = tmp;
                }
                parent[rv] = ru;
                compSize[ru] += compSize[rv];
            }
        }
    }
    vector<int> cnt(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        int root = findRoot(i);
        cnt[root]++;
    }
    const long long MOD = 1000000007LL;
    long long e1 = 0;
    long long e2 = 0;
    long long e3 = 0;
    for (int i = 1; i <= N; i++) {
        if (cnt[i] > 0) {
            long long s = cnt[i] % MOD;
            e3 = (e3 + e2 * s) % MOD;
            e2 = (e2 + e1 * s) % MOD;
            e1 = (e1 + s) % MOD;
        }
    }
    cout << e3 % MOD << "\n";   
    return 0;
}
