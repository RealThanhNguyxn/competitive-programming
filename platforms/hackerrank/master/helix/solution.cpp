#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */
    int N;
    int Q;
    if (scanf("%d %d", &N, &Q) != 2) {
        return 0;
    }
    struct Treap {
        struct Node {
            int pr;
            int l;
            int r;
            int p;
            int sz;
            bool rev;
            Node() : pr(0), l(0), r(0), p(0), sz(1), rev(false) {
            }
        };
        vector<Node> t;
        unsigned long long rngState;
        Treap(int n) : rngState(88172645463325252ULL) {
            t.assign(n + 1, Node());
            t[0].sz = 0;
            for (int i = 1; i <= n; ++i) {
                t[i].pr = nextPriority();
                t[i].sz = 1;
            }
        }
        int nextPriority() {
            rngState ^= rngState << 13;
            rngState ^= rngState >> 7;
            rngState ^= rngState << 17;
            return (int)(rngState >> 32);
        }
        int getSize(int v) {
            return v ? t[v].sz : 0;
        }
        void upd(int v) {
            if (v) {
                t[v].sz = 1 + getSize(t[v].l) + getSize(t[v].r);
            }
        }
        void push(int v) {
            if (v && t[v].rev) {
                t[v].rev = false;
                swap(t[v].l, t[v].r);
                if (t[v].l) {
                    t[t[v].l].rev = !t[t[v].l].rev;
                }
                if (t[v].r) {
                    t[t[v].r].rev = !t[t[v].r].rev;
                }
            }
        }
        void split(int v, int k, int& l, int& r) {
            if (!v) {
                l = 0;
                r = 0;
                return;
            }
            push(v);
            if (getSize(t[v].l) >= k) {
                split(t[v].l, k, l, t[v].l);
                if (t[v].l) {
                    t[t[v].l].p = v;
                }
                r = v;
                t[r].p = 0;
                upd(r);
            } else {
                split(t[v].r, k - getSize(t[v].l) - 1, t[v].r, r);
                if (t[v].r) {
                    t[t[v].r].p = v;
                }
                l = v;
                t[l].p = 0;
                upd(l);
            }
        }
        int merge(int a, int b) {
            if (!a) {
                if (b) {
                    t[b].p = 0;
                }
                return b;
            }
            if (!b) {
                t[a].p = 0;
                return a;
            }
            if (t[a].pr < t[b].pr) {
                push(a);
                t[a].r = merge(t[a].r, b);
                if (t[a].r) {
                    t[t[a].r].p = a;
                }
                upd(a);
                t[a].p = 0;
                return a;
            } else {
                push(b);
                t[b].l = merge(a, t[b].l);
                if (t[b].l) {
                    t[t[b].l].p = b;
                }
                upd(b);
                t[b].p = 0;
                return b;
            }
        }
        int kth(int v, int k) {
            int cur = v;
            while (cur) {
                push(cur);
                int leftSize = getSize(t[cur].l);
                if (k == leftSize + 1) {
                    return cur;
                } else if (k <= leftSize) {
                    cur = t[cur].l;
                } else {
                    k = k - leftSize - 1;
                    cur = t[cur].r;
                }
            }
            return 0;
        }
        int indexOf(int v) {
            vector<int> path;
            int cur = v;
            while (cur) {
                path.push_back(cur);
                cur = t[cur].p;
            }
            for (int i = (int)path.size() - 1; i >= 0; --i) {
                push(path[i]);
            }
            int idx = getSize(t[v].l) + 1;
            cur = v;
            while (t[cur].p) {
                int par = t[cur].p;
                if (t[par].r == cur) {
                    idx += getSize(t[par].l) + 1;
                }
                cur = par;
            }
            return idx;
        }
    };
    Treap tr(N);
    int root = 0;
    for (int i = 1; i <= N; ++i) {
        root = tr.merge(root, i);
    }
    for (int i = 0; i < Q; ++i) {
        int type;
        scanf("%d", &type);
        if (type == 1) {
            int A;
            int B;
            scanf("%d %d", &A, &B);
            if (A > B) {
                swap(A, B);
            }
            int a;
            int b;
            int c;
            int tmp;
            tr.split(root, A - 1, a, tmp);
            tr.split(tmp, B - A + 1, b, c);
            if (b) {
                tr.t[b].rev = !tr.t[b].rev;
            }
            root = tr.merge(a, tr.merge(b, c));
        } else if (type == 2) {
            int A;
            scanf("%d", &A);
            int x = tr.indexOf(A);
            printf("element %d is at position %d\n", A, x);
        } else {
            int A;
            scanf("%d", &A);
            int x = tr.kth(root, A);
            printf("element at position %d is %d\n", A, x);
        }
    }    return 0;
}
