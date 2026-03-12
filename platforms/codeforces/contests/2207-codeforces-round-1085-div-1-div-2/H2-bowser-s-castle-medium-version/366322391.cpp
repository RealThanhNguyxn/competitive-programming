#include <bits/stdc++.h>
using namespace std;

static const int INF = 1000000000;
static const int CLIP = 100000;

struct Node {
    int L, R;
    bool up;   // 1 = max, 0 = min
    bool leaf;
    vector<Node*> ch;

    Node(int l, int r, const vector<Node*>& kids, bool type)
        : L(l), R(r), up(type), leaf(l == r), ch(kids) {}

    int eval(const vector<int>& x) const {
        if (leaf) return x[L];
        int res = up ? -INF : INF;
        for (auto* c : ch) {
            int v = c->eval(x);
            if (up) res = max(res, v);
            else res = min(res, v);
        }
        return res;
    }
};

int get_int() {
    int x;
    cin >> x;
    if (!cin || x == -1) exit(0);
    return x;
}

// Q is 1-indexed, values are small signed ints; shift them into [1, 1e9].
int ask(const vector<int>& Q) {
    cout << "? ";
    for (int i = 1; i < (int)Q.size(); i++) {
        int v = max(-CLIP, min(CLIP, Q[i])) + CLIP + 1;
        cout << v << (i + 1 == (int)Q.size() ? '\n' : ' ');
    }
    cout.flush();
    return get_int() - CLIP - 1;
}

// Smallest M in [L, R] such that
// [L..M] = up, [M+1..R] = !up
// makes the answer equal to up.
int bs_fwd(int L, int R, bool up, const vector<int>& defaults) {
    int lo = L, hi = R;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        vector<int> q = defaults;
        for (int i = L; i <= mid; i++) q[i] = up;
        for (int i = mid + 1; i <= R; i++) q[i] = !up;
        if (ask(q) == (int)up) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// Largest M in [L, R] such that
// [L..M-1] = !up, [M..R] = up
// makes the answer equal to up.
int bs_rev(int L, int R, bool up, const vector<int>& defaults) {
    int lo = L, hi = R;
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        vector<int> q = defaults;
        for (int i = L; i <= mid - 1; i++) q[i] = !up;
        for (int i = mid; i <= R; i++) q[i] = up;
        if (ask(q) == (int)up) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

Node* recover_interval(int L, int R, const vector<int>& defaults) {
    if (L == R) return new Node(L, R, {}, 0);

    int s = bs_fwd(L, R, 1, defaults);
    int t = bs_rev(L, R, 1, defaults);
    bool up = (s < t);  // 1 = max, 0 = min

    vector<int> neutral = defaults;
    for (int i = L; i <= R; i++) neutral[i] = !up;

    int m_fwd = bs_fwd(L, R, up, neutral);
    int k_fwd = bs_fwd(m_fwd + 1, R, up, neutral);
    int m_rev = bs_rev(L, R, up, neutral);
    int k_rev = bs_rev(L, m_rev - 1, up, neutral);

    vector<int> g_fwd = neutral, g_rev = neutral;
    for (int i = L; i < k_fwd; i++) g_fwd[i] = up;
    for (int i = R; i > k_rev; i--) g_rev[i] = up;

    int fwd_take = -1, rev_take = -1, cut = -1;

    for (int step = 0;; step++) {
        // Scan from the left
        g_fwd[L + step] = !up;
        if (ask(g_fwd) != (int)up) {
            g_fwd[L + step] = up;
            fwd_take = L + step;
        }

        vector<int> check_fwd = g_fwd;
        for (int j = L + step + 1; j <= R; j++) check_fwd[j] = !up;

        if (ask(check_fwd) == (int)up) {
            cut = fwd_take;
            break;
        }

        // Scan from the right
        g_rev[R - step] = !up;
        if (ask(g_rev) != (int)up) {
            g_rev[R - step] = up;
            rev_take = R - step;
        }

        vector<int> check_rev = g_rev;
        for (int j = L; j <= R - step - 1; j++) check_rev[j] = !up;

        if (ask(check_rev) == (int)up) {
            cut = rev_take - 1;
            break;
        }
    }

    vector<int> left_defaults = neutral;
    for (int i = cut + 1; i <= R; i++) left_defaults[i] = !up;

    vector<int> right_defaults = neutral;
    for (int i = L; i <= cut; i++) right_defaults[i] = !up;

    vector<Node*> kids;
    kids.push_back(recover_interval(L, cut, left_defaults));
    kids.push_back(recover_interval(cut + 1, R, right_defaults));
    return new Node(L, R, kids, up);
}

int main() {
    int T = get_int();
    while (T--) {
        int N = get_int();

        Node* root = recover_interval(1, N, vector<int>(N + 1, 0));

        cout << "!" << '\n';
        cout.flush();

        while (true) {
            vector<int> q(N + 1);
            int first = get_int();
            if (first == 0) break;
            q[1] = first;
            for (int i = 2; i <= N; i++) q[i] = get_int();
            cout << root->eval(q) << '\n';
            cout.flush();
        }
    }
    return 0;
}