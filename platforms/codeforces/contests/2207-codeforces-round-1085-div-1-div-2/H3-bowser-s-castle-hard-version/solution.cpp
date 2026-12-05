#include <bits/stdc++.h>
using namespace std;

static const int INF = 1000000000;
static const int CLIP = 100000;

int get_int() {
    int x;
    cin >> x;
    if (!cin || x == -1) exit(0);
    return x;
}

// Internal values may be negative/small; shift to [1, 1e9] before sending.
int ask(const vector<int>& q) {
    cout << "? ";
    for (int i = 1; i < (int)q.size(); i++) {
        int v = max(-CLIP, min(CLIP, q[i])) + CLIP + 1;
        cout << v << (i + 1 == (int)q.size() ? '\n' : ' ');
    }
    cout.flush();
    return get_int() - CLIP - 1;
}

struct Node {
    int L, R;
    bool is_max, leaf;
    vector<Node*> ch;

    Node(int l, int r, vector<Node*> kids, bool mx)
        : L(l), R(r), is_max(mx), leaf(l == r), ch(move(kids)) {}

    int eval(const vector<int>& x) const {
        if (leaf) return x[L];
        int res = is_max ? -INF : INF;
        for (auto* c : ch) {
            int v = c->eval(x);
            if (is_max) res = max(res, v);
            else res = min(res, v);
        }
        return res;
    }

    void flatten() {
        if (leaf) return;
        vector<Node*> out;
        for (auto* c : ch) {
            c->flatten();
            if (!c->leaf && c->is_max == is_max) {
                for (auto* gc : c->ch) out.push_back(gc);
            } else {
                out.push_back(c);
            }
        }
        ch = move(out);
    }
};

Node* recover_interval(int L, int R, const vector<int>& defaults) {
    if (L == R) return new Node(L, R, {}, false);

    // Ask x_i = i on [L..R].
    vector<int> q = defaults;
    for (int i = L; i <= R; i++) q[i] = i;
    int cut = ask(q);

    // Endpoint cases.
    if (cut == R) {
        vector<int> nd = defaults;
        nd[cut] = -INF;  // max(rest, -INF) = rest
        Node* rest = recover_interval(L, R - 1, nd);
        return new Node(L, R, {rest, new Node(R, R, {}, false)}, true);
    }
    if (cut == L) {
        vector<int> nd = defaults;
        nd[cut] = INF;   // min(INF, rest) = rest
        Node* rest = recover_interval(L + 1, R, nd);
        return new Node(L, R, {new Node(L, L, {}, false), rest}, false);
    }

    // Reconstruct the two alternating chains meeting at x_cut.
    vector<int> left_defaults = defaults;
    for (int i = cut + 1; i <= R; i++) left_defaults[i] = INF;

    vector<int> right_defaults = defaults;
    for (int i = L; i < cut; i++) right_defaults[i] = -INF;

    Node* left = recover_interval(L, cut, left_defaults);
    Node* right = recover_interval(cut, R, right_defaults);

    left->flatten();
    right->flatten();

    vector<Node*> left_parts = left->ch;
    vector<Node*> right_parts = right->ch;

    // Remove the shared center leaf x_cut from both sides.
    left_parts.pop_back();
    reverse(right_parts.begin(), right_parts.end());
    right_parts.pop_back();

    Node* cur = new Node(cut, cut, {}, false); // just x_cut

    // Merge from inside out.
    while (!left_parts.empty() && !right_parts.empty()) {
        Node* A = left_parts.back();   // nearest left piece
        Node* B = right_parts.back();  // nearest right piece

        vector<int> mq = defaults;
        for (int i = L; i < A->L; i++) mq[i] = 0;
        for (int i = A->L; i <= A->R; i++) mq[i] = 3;
        for (int i = A->R + 1; i < B->L; i++) mq[i] = 2;
        for (int i = B->L; i <= B->R; i++) mq[i] = 1;
        for (int i = B->R + 1; i <= R; i++) mq[i] = 4;

        int ans = ask(mq);

        if (ans == 3) {
            // Right piece attaches next outside a MIN.
            cur = new Node(cur->L, B->R, {cur, B}, false);
            cur->flatten();
            right_parts.pop_back();
        } else {
            // ans == 1
            // Left piece attaches next outside a MAX.
            cur = new Node(A->L, cur->R, {A, cur}, true);
            cur->flatten();
            left_parts.pop_back();
        }
    }

    while (!left_parts.empty()) {
        Node* A = left_parts.back();
        cur = new Node(A->L, cur->R, {A, cur}, true);
        cur->flatten();
        left_parts.pop_back();
    }

    while (!right_parts.empty()) {
        Node* B = right_parts.back();
        cur = new Node(cur->L, B->R, {cur, B}, false);
        cur->flatten();
        right_parts.pop_back();
    }

    return cur;
}

int main() {
    int T = get_int();
    while (T--) {
        int N = get_int();

        Node* root = recover_interval(1, N, vector<int>(N + 1, 0));

        cout << "!" << '\n';
        cout.flush();

        while (true) {
            vector<int> x(N + 1);
            int first = get_int();
            if (first == 0) break;
            x[1] = first;
            for (int i = 2; i <= N; i++) x[i] = get_int();
            cout << root->eval(x) << '\n';
            cout.flush();
        }
    }
    return 0;
}