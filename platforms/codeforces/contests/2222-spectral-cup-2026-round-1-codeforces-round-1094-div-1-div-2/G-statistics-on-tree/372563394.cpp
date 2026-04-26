#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Node {
    int key, pr;
    ll cnt, sum, pending, lazy;
    int nodes;
    Node *l, *r;

    Node(int k, ll c, ll p, uint32_t pri)
        : key(k), pr((int)pri), cnt(c), sum(c),
          pending(p), lazy(0), nodes(1), l(nullptr), r(nullptr) {}
};

static uint32_t rng_state = 712367821u;

uint32_t rng32() {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

ll getsum(Node* t) {
    return t ? t->sum : 0;
}

int getnodes(Node* t) {
    return t ? t->nodes : 0;
}

void pull(Node* t) {
    if (!t) return;
    t->sum = t->cnt + getsum(t->l) + getsum(t->r);
    t->nodes = 1 + getnodes(t->l) + getnodes(t->r);
}

void apply_lazy(Node* t, ll v) {
    if (!t) return;
    t->lazy += v;
    t->pending += v * t->cnt;
}

void push(Node* t) {
    if (!t || t->lazy == 0) return;
    apply_lazy(t->l, t->lazy);
    apply_lazy(t->r, t->lazy);
    t->lazy = 0;
}

// a: keys < key, b: keys >= key
void split(Node* t, int key, Node*& a, Node*& b) {
    if (!t) {
        a = b = nullptr;
        return;
    }

    push(t);

    if (t->key < key) {
        split(t->r, key, t->r, b);
        a = t;
        pull(a);
    } else {
        split(t->l, key, a, t->l);
        b = t;
        pull(b);
    }
}

Node* merge_t(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;

    if (a->pr < b->pr) {
        push(a);
        a->r = merge_t(a->r, b);
        pull(a);
        return a;
    } else {
        push(b);
        b->l = merge_t(a, b->l);
        pull(b);
        return b;
    }
}

void flush(Node* t, vector<ll>& ans) {
    if (!t) return;

    push(t);
    flush(t->l, ans);

    if (t->pending) {
        ans[t->key] += t->pending;
        t->pending = 0;
    }

    flush(t->r, ans);
    pull(t);
}

void insert_key(Node*& root, int key, ll cnt, ll pending) {
    if (cnt == 0) return;

    Node *a, *b, *m, *c;
    split(root, key, a, b);
    split(b, key + 1, m, c);

    if (!m) {
        m = new Node(key, cnt, pending, rng32());
    } else {
        push(m);
        m->cnt += cnt;
        m->pending += pending;
        pull(m);
    }

    root = merge_t(merge_t(a, m), c);
}

void insert_node(Node*& root, Node* item) {
    if (!item || item->cnt == 0) return;

    item->l = item->r = nullptr;
    item->lazy = 0;
    pull(item);

    Node *a, *b, *m, *c;
    split(root, item->key, a, b);
    split(b, item->key + 1, m, c);

    if (!m) {
        m = item;
    } else {
        push(m);
        m->cnt += item->cnt;
        m->pending += item->pending;
        pull(m);
    }

    root = merge_t(merge_t(a, m), c);
}

ll count_less(Node* t, int key) {
    if (!t) return 0;

    push(t);

    if (t->key >= key) {
        return count_less(t->l, key);
    }

    return getsum(t->l) + t->cnt + count_less(t->r, key);
}

void range_add_ge(Node*& root, int key, ll add) {
    if (!root || add == 0) return;

    Node *a, *b;
    split(root, key, a, b);
    apply_lazy(b, add);
    root = merge_t(a, b);
}

void add_query(Node*& root, int k, ll times, vector<ll>& ans) {
    if (!root || times == 0) return;

    k = max(k, 1);

    ll less = count_less(root, k);
    if (less) ans[k] += less * times;

    range_add_ge(root, k, times);
}

ll flush_count(Node* t, vector<ll>& ans) {
    if (!t) return 0;

    push(t);

    ll res = flush_count(t->l, ans);

    if (t->pending) {
        ans[t->key] += t->pending;
        t->pending = 0;
    }

    res += t->cnt;
    res += flush_count(t->r, ans);

    return res;
}

// Replace every key < c by c.
// Pending contributions at old keys must be flushed first.
void chmax_all(Node*& root, int c, vector<ll>& ans) {
    if (!root) return;

    Node *a, *b;
    split(root, c, a, b);

    ll moved = flush_count(a, ans);
    if (moved) insert_key(b, c, moved, 0);

    root = b;
}

void absorb(Node*& big, Node* small) {
    if (!small) return;

    push(small);

    Node* L = small->l;
    Node* R = small->r;

    small->l = small->r = nullptr;
    pull(small);

    absorb(big, L);
    absorb(big, R);
    insert_node(big, small);
}

Node* meld(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;

    if (getnodes(a) < getnodes(b)) swap(a, b);

    absorb(a, b);
    return a;
}

template<class F>
void visit(Node* t, F&& f) {
    if (!t) return;

    push(t);
    visit(t->l, f);
    f(t->key, t->cnt);
    visit(t->r, f);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<vector<int>> adj(n + 1);

        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> parent(n + 1, 0), order;
        order.reserve(n);

        parent[1] = -1;
        order.push_back(1);

        for (int i = 0; i < (int)order.size(); i++) {
            int v = order[i];

            for (int to : adj[v]) {
                if (to == parent[v]) continue;
                parent[to] = v;
                order.push_back(to);
            }
        }

        vector<int> sub(n + 1, 1);

        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];

            for (int to : adj[v]) {
                if (parent[to] == v) {
                    sub[v] += sub[to];
                }
            }
        }

        vector<Node*> ds(n + 1, nullptr);
        vector<ll> ans(n + 1, 0);

        for (int idx = n - 1; idx >= 0; idx--) {
            int v = order[idx];

            vector<int> children;
            int heavy = 0;

            for (int to : adj[v]) {
                if (parent[to] == v) {
                    children.push_back(to);

                    if (!heavy || sub[to] > sub[heavy]) {
                        heavy = to;
                    }
                }
            }

            // Pair (v, v): no edge is removed.
            ans[n]++;

            // Pair (v, u), u in heavy subtree.
            if (heavy) {
                add_query(ds[heavy], n - sub[heavy], 1, ans);
            }

            vector<int> light_sizes;

            for (int c : children) {
                if (c == heavy) continue;

                int s = sub[c];
                light_sizes.push_back(s);

                // Pair (v, u), u in light subtree.
                // The component containing v dominates.
                ans[n - s] += s;

                // Pair light subtree with heavy subtree.
                if (heavy) {
                    int base = n - sub[heavy] - s;

                    visit(ds[c], [&](int score, ll cnt) {
                        int k = max(score, base);
                        add_query(ds[heavy], k, cnt, ans);
                    });
                }
            }

            // Pairs in two distinct light subtrees.
            if (!light_sizes.empty()) {
                sort(light_sizes.begin(), light_sizes.end());

                vector<pair<int, ll>> groups;

                for (int i = 0; i < (int)light_sizes.size(); ) {
                    int j = i;

                    while (j < (int)light_sizes.size() &&
                           light_sizes[j] == light_sizes[i]) {
                        j++;
                    }

                    groups.push_back({light_sizes[i], j - i});
                    i = j;
                }

                for (int i = 0; i < (int)groups.size(); i++) {
                    ll a = groups[i].first;
                    ll ca = groups[i].second;

                    if (ca >= 2) {
                        ans[n - 2 * a] += ca * (ca - 1) / 2 * a * a;
                    }

                    for (int j = i + 1; j < (int)groups.size(); j++) {
                        ll b = groups[j].first;
                        ll cb = groups[j].second;

                        ans[n - a - b] += ca * a * cb * b;
                    }
                }
            }

            // Build DS[v]:
            // down(v, u) = max(down(child, u), sub[v] - sub[child]).
            Node* cur = nullptr;

            if (heavy) {
                chmax_all(ds[heavy], sub[v] - sub[heavy], ans);
                cur = ds[heavy];
            }

            for (int c : children) {
                if (c == heavy) continue;

                chmax_all(ds[c], sub[v] - sub[c], ans);
                cur = meld(cur, ds[c]);
            }

            insert_key(cur, sub[v], 1, 0);
            ds[v] = cur;
        }

        flush(ds[1], ans);

        for (int i = 1; i <= n; i++) {
            if (i > 1) cout << ' ';
            cout << ans[i];
        }

        cout << '\n';
    }

    return 0;
}