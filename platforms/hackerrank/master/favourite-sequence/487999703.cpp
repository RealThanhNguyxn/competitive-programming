#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    int N;
    if (scanf("%d", &N) != 1) {
        return 0;
    }
    vector<vector<int>> seqs;
    vector<int> all;
    for (int i = 0; i < N; i++) {
        int len;
        scanf("%d", &len);
        vector<int> s;
        for (int j = 0; j < len; j++) {
            int x;
            scanf("%d", &x);
            s.push_back(x);
            all.push_back(x);
        }
        seqs.push_back(s);
    }
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    int V = (int)all.size();
    vector<vector<int>> adj(V);
    vector<int> indeg(V, 0);
    for (size_t i = 0; i < seqs.size(); i++) {
        for (size_t j = 1; j < seqs[i].size(); j++) {
            int u = lower_bound(all.begin(), all.end(), seqs[i][j - 1]) - all.begin();
            int v = lower_bound(all.begin(), all.end(), seqs[i][j]) - all.begin();
            adj[u].push_back(v);
            indeg[v]++;
        }
    }
    vector<int> heap;
    for (int i = 0; i < V; i++) {
        if (indeg[i] == 0) {
            heap.push_back(-i);
            push_heap(heap.begin(), heap.end());
        }
    }
    vector<int> ans;
    while (!heap.empty()) {
        pop_heap(heap.begin(), heap.end());
        int u = -heap.back();
        heap.pop_back();
        ans.push_back(all[u]);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            indeg[v]--;
            if (indeg[v] == 0) {
                heap.push_back(-v);
                push_heap(heap.begin(), heap.end());
            }
        }
    }
    for (size_t i = 0; i < ans.size(); i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", ans[i]);
    }
    printf("\n");   
    return 0;
}
