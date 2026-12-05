#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) {
        return 0;
    }
    vector<vector<int>> adj(N + 1);
    vector<pair<int, int>> edges;
    for (int i = 0; i < M; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        adj[x].push_back(y);
        adj[y].push_back(x);
        edges.push_back(make_pair(x, y));
    }
    const int T = 400;
    vector<int> isHeavy(N + 1, 0);
    vector<int> heavyList;
    for (int i = 1; i <= N; i++) {
        if ((int)adj[i].size() > T) {
            isHeavy[i] = 1;
            heavyList.push_back(i);
        }
    }
    vector<int> cnt(N + 1, 0);
    vector<int> mark(N + 1, 0);
    int curMark = 1;
    vector<int> touched;
    long long S = 0;
    for (int u = 1; u <= N; u++) {
        touched.clear();
        for (size_t ei = 0; ei < adj[u].size(); ei++) {
            int x = adj[u][ei];
            if (isHeavy[x]) {
                continue;
            }
            for (size_t ej = 0; ej < adj[x].size(); ej++) {
                int w = adj[x][ej];
                if (w <= u) {
                    continue;
                }
                if (cnt[w] == 0) {
                    touched.push_back(w);
                }
                cnt[w]++;
            }
        }
        for (size_t i = 0; i < touched.size(); i++) {
            int w = touched[i];
            S += (long long)cnt[w] * (cnt[w] - 1) / 2;
            cnt[w] = 0;
        }
    }
    for (size_t hi = 0; hi < heavyList.size(); hi++) {
        int h1 = heavyList[hi];
        curMark++;
        for (size_t i = 0; i < adj[h1].size(); i++) {
            mark[adj[h1][i]] = curMark;
        }
        for (size_t hj = hi + 1; hj < heavyList.size(); hj++) {
            int h2 = heavyList[hj];
            long long common = 0;
            for (size_t i = 0; i < adj[h2].size(); i++) {
                if (mark[adj[h2][i]] == curMark) {
                    common++;
                }
            }
            S += common * (common - 1) / 2;
        }
    }
    for (size_t hi = 0; hi < heavyList.size(); hi++) {
        int h = heavyList[hi];
        curMark++;
        for (size_t i = 0; i < adj[h].size(); i++) {
            mark[adj[h][i]] = curMark;
        }
        touched.clear();
        for (size_t ei = 0; ei < edges.size(); ei++) {
            int a = edges[ei].first;
            int b = edges[ei].second;
            if (mark[a] == curMark) {
                if (cnt[b] == 0) {
                    touched.push_back(b);
                }
                cnt[b]++;
            }
            if (mark[b] == curMark) {
                if (cnt[a] == 0) {
                    touched.push_back(a);
                }
                cnt[a]++;
            }
        }
        for (size_t i = 0; i < touched.size(); i++) {
            int x = touched[i];
            if (!isHeavy[x]) {
                S += (long long)cnt[x] * (cnt[x] - 1) / 2;
            }
            cnt[x] = 0;
        }
    }
    printf("%lld\n", S / 2);   
    return 0;
}
