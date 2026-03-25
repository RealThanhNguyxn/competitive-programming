#include <bits/stdc++.h>
using namespace std;

struct Cand {
    int dist, leaf, from; // from = which child produced it
};

static inline bool better(const Cand& a, const Cand& b) {
    if (a.dist != b.dist) return a.dist > b.dist;
    return a.leaf < b.leaf;
}

struct TopK {
    int need;
    long long sum_big = 0;
    set<pair<long long,int>> small, big; // sorted by (value, id)

    TopK(int need = 0): need(need) {}

    void rebalance() {
        while ((int)big.size() < need && !small.empty()) {
            auto it = prev(small.end());
            sum_big += it->first;
            big.insert(*it);
            small.erase(it);
        }
        while ((int)big.size() > need) {
            auto it = big.begin();
            sum_big -= it->first;
            small.insert(*it);
            big.erase(it);
        }
        while (!small.empty() && !big.empty()) {
            auto it_small = prev(small.end());
            auto it_big = big.begin();
            if (it_small->first > it_big->first ||
                (it_small->first == it_big->first && it_small->second < it_big->second)) {
                sum_big += it_small->first - it_big->first;
                auto a = *it_small, b = *it_big;
                small.erase(it_small);
                big.erase(it_big);
                small.insert(b);
                big.insert(a);
            } else break;
        }
    }

    void add(pair<long long,int> x) {
        if (need == 0) {
            small.insert(x);
            return;
        }
        if ((int)big.size() < need) {
            big.insert(x);
            sum_big += x.first;
        } else {
            auto it = big.begin(); // smallest inside top-k
            if (x.first > it->first ||
                (x.first == it->first && x.second < it->second)) {
                sum_big -= it->first;
                small.insert(*it);
                big.erase(it);
                big.insert(x);
                sum_big += x.first;
            } else {
                small.insert(x);
            }
        }
        rebalance();
    }

    void remove(pair<long long,int> x) {
        auto itb = big.find(x);
        if (itb != big.end()) {
            sum_big -= itb->first;
            big.erase(itb);
        } else {
            small.erase(x);
        }
        rebalance();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;

        vector<long long> a(n + 1);
        long long answer = 0;
        for (int i = 1; i <= n; ++i) {
            cin >> a[i];
            answer = max(answer, a[i]);
        }

        vector<vector<int>> g(n + 1);
        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        if (k == 1) {
            cout << answer << '\n';
            continue;
        }

        // Root at 1
        vector<int> parent(n + 1, 0), order;
        order.reserve(n);
        order.push_back(1);
        parent[1] = -1;
        for (int i = 0; i < (int)order.size(); ++i) {
            int v = order[i];
            for (int to : g[v]) {
                if (to == parent[v]) continue;
                parent[to] = v;
                order.push_back(to);
            }
        }

        vector<vector<int>> children(n + 1);
        for (int v = 2; v <= n; ++v) {
            children[parent[v]].push_back(v);
        }

        const Cand NEG = {-1000000000, (int)1e9, -1};
        vector<Cand> down(n + 1), best1(n + 1, NEG), best2(n + 1, NEG), out(n + 1, NEG);

        // down[v]
        for (int idx = n - 1; idx >= 0; --idx) {
            int v = order[idx];
            if (children[v].empty()) {
                down[v] = {0, v, -1};
            } else {
                Cand b1 = NEG, b2 = NEG;
                for (int c : children[v]) {
                    Cand cand = {down[c].dist + 1, down[c].leaf, c};
                    if (better(cand, b1)) {
                        b2 = b1;
                        b1 = cand;
                    } else if (better(cand, b2)) {
                        b2 = cand;
                    }
                }
                best1[v] = b1;
                best2[v] = b2;
                down[v] = {b1.dist, b1.leaf, -1};
            }
        }

        // parentDest[c] and out[c]
        vector<int> parentDest(n + 1, 0);
        for (int v : order) {
            for (int c : children[v]) {
                Cand use = (best1[v].from == c ? best2[v] : best1[v]);
                Cand cur = better(out[v], use) ? out[v] : use;

                // If nothing exists outside c-subtree, then the component is only {v},
                // so v itself is the destination leaf.
                if (cur.dist < -100000000) {
                    parentDest[c] = v;
                    out[c] = {1, v, -1};
                } else {
                    parentDest[c] = cur.leaf;
                    out[c] = {cur.dist + 1, cur.leaf, -1};
                }
            }
        }

        // Initial buckets for root = 1
        vector<long long> bucket(n + 1, 0);
        for (int v = 2; v <= n; ++v) {
            bucket[down[v].leaf] += a[v];
        }

        TopK ds(k - 1);
        for (int i = 1; i <= n; ++i) ds.add({bucket[i], i});

        vector<long long> score(n + 1, 0);
        score[1] = a[1] + ds.sum_big;
        answer = max(answer, score[1]);

        auto apply_bucket = [&](int x, long long delta) {
            ds.remove({bucket[x], x});
            bucket[x] += delta;
            ds.add({bucket[x], x});
        };

        function<void(int)> dfs = [&](int v) {
            for (int c : children[v]) {
                // root moves v -> c
                apply_bucket(down[c].leaf, -a[c]);     // c stops contributing
                apply_bucket(parentDest[c], +a[v]);    // v starts contributing

                score[c] = a[c] + ds.sum_big;
                answer = max(answer, score[c]);

                dfs(c);

                // rollback
                apply_bucket(parentDest[c], -a[v]);
                apply_bucket(down[c].leaf, +a[c]);
            }
        };

        dfs(1);
        cout << answer << '\n';
    }

    return 0;
}