#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    struct Node {
        long long val;
        int pr;
        int sz;
        Node *l;
        Node *r;
        Node(long long v, int p) {
            val = v;
            pr = p;
            sz = 1;
            l = nullptr;
            r = nullptr;
        }
        static int getSize(Node *t) {
            if (t == nullptr) {
                return 0;
            }
            return t->sz;
        }
        static void upd(Node *t) {
            if (t != nullptr) {
                t->sz = 1 + getSize(t->l) + getSize(t->r);
            }
        }
        static void split(Node *t, int k, Node *&l, Node *&r) {
            if (t == nullptr) {
                l = nullptr;
                r = nullptr;
                return;
            }
            if (getSize(t->l) >= k) {
                split(t->l, k, l, t->l);
                r = t;
                upd(r);
            } else {
                split(t->r, k - getSize(t->l) - 1, t->r, r);
                l = t;
                upd(l);
            }
        }
        static Node *merge(Node *l, Node *r) {
            if (l == nullptr) {
                return r;
            }
            if (r == nullptr) {
                return l;
            }
            if (l->pr > r->pr) {
                l->r = merge(l->r, r);
                upd(l);
                return l;
            } else {
                r->l = merge(l, r->l);
                upd(r);
                return r;
            }
        }
        static void inorder(Node *t, vector<long long> &out) {
            if (t == nullptr) {
                return;
            }
            inorder(t->l, out);
            out.push_back(t->val);
            inorder(t->r, out);
        }
    };
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    int M;
    if (!(cin >> N >> M)) {
        return 0;
    }
    vector<long long> a(N);
    for (int i = 0; i < N; i++) {
        cin >> a[i];
    }
    unsigned int rngState = 123456789u;
    Node *root = nullptr;
    for (int i = 0; i < N; i++) {
        rngState = rngState * 1664525u + 1013904223u;
        int pr = (int)(rngState >> 1);
        Node *nd = new Node(a[i], pr);
        root = Node::merge(root, nd);
    }
    for (int q = 0; q < M; q++) {
        int type;
        int i;
        int j;
        cin >> type >> i >> j;
        int l = i - 1;
        int r = j - 1;
        if (l < 0) {
            l = 0;
        }
        if (r >= N) {
            r = N - 1;
        }
        if (l > r) {
            continue;
        }
        int len = r - l + 1;
        Node *A = nullptr;
        Node *BC = nullptr;
        Node *B = nullptr;
        Node *C = nullptr;
        Node::split(root, l, A, BC);
        Node::split(BC, len, B, C);
        if (type == 1) {
            root = Node::merge(B, Node::merge(A, C));
        } else {
            root = Node::merge(Node::merge(A, C), B);
        }
    }
    vector<long long> out;
    out.reserve(N);
    Node::inorder(root, out);
    long long diff = 0;
    if ((int)out.size() >= 1) {
        diff = out[0] - out[(int)out.size() - 1];
        if (diff < 0) {
            diff = -diff;
        }
    }
    cout << diff << "\n";
    for (int i = 0; i < (int)out.size(); i++) {
        if (i > 0) {
            cout << ' ';
        }
        cout << out[i];
    }
    if ((int)out.size() > 0) {
        cout << "\n";
    }   
    return 0;
}
