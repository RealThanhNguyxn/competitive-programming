#include <bits/stdc++.h>
using namespace std;

struct Node {
    bool leaf;
    bool is_max;
    int id;              // valid if leaf
    Node *left, *right;  // valid if !leaf

    Node(int pos) : leaf(true), is_max(false), id(pos), left(nullptr), right(nullptr) {}
    Node(bool mx, Node* l, Node* r) : leaf(false), is_max(mx), id(-1), left(l), right(r) {}

    int eval(const vector<int>& x) const {
        if (leaf) return x[id];
        int a = left->eval(x);
        int b = right->eval(x);
        return is_max ? max(a, b) : min(a, b);
    }
};

static const int SHIFT = 100000;
int N;

int read_int() {
    int x;
    cin >> x;
    if (!cin || x == -1) exit(0);
    return x;
}

// Query values are represented internally as small signed ints.
// We shift them into [1, 1e9] before sending.
int ask(const vector<int>& q) {
    cout << "?";
    for (int i = 1; i <= N; ++i) {
        int v = q[i];
        v = max(-SHIFT, min(SHIFT, v));
        cout << ' ' << (v + SHIFT + 1);
    }
    cout << endl;
    return read_int() - SHIFT - 1;
}

// Smallest m in [L, R] such that
// [L..m] = up, [m+1..R] = !up
// makes the answer equal to up.
int first_pos(int L, int R, int up, const vector<int>& base) {
    int lo = L, hi = R;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        vector<int> q = base;
        for (int i = L; i <= mid; ++i) q[i] = up;
        for (int i = mid + 1; i <= R; ++i) q[i] = !up;
        if (ask(q) == up) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// Largest m in [L, R] such that
// [L..m-1] = !up, [m..R] = up
// makes the answer equal to up.
int last_pos(int L, int R, int up, const vector<int>& base) {
    int lo = L, hi = R;
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        vector<int> q = base;
        for (int i = L; i < mid; ++i) q[i] = !up;
        for (int i = mid; i <= R; ++i) q[i] = up;
        if (ask(q) == up) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

Node* build(int L, int R, const vector<int>& defaults) {
    if (L == R) return new Node(L);

    // Determine the top operation.
    int s = first_pos(L, R, 1, defaults);
    int t = last_pos(L, R, 1, defaults);
    bool is_max = (s < t);

    // Neutralize the current interval to the opposite value.
    vector<int> neutral = defaults;
    for (int i = L; i <= R; ++i) neutral[i] = !is_max;

    // These four searches are the setup used in the official solution
    // before scanning for a valid binary cut.
    int mf = first_pos(L, R, is_max, neutral);
    int kf = first_pos(mf + 1, R, is_max, neutral);
    int mr = last_pos(L, R, is_max, neutral);
    int kr = last_pos(L, mr - 1, is_max, neutral);

    vector<int> from_left = neutral;
    vector<int> from_right = neutral;

    for (int i = L; i < kf; ++i) from_left[i] = is_max;
    for (int i = R; i > kr; --i) from_right[i] = is_max;

    int left_take = -1, right_take = -1, cut = -1;

    for (int step = 0;; ++step) {
        if (L + step <= R) {
            from_left[L + step] = !is_max;
            if (ask(from_left) != is_max) {
                from_left[L + step] = is_max;
                left_take = L + step;
            }

            vector<int> check = from_left;
            for (int j = L + step + 1; j <= R; ++j) check[j] = !is_max;

            if (ask(check) == is_max) {
                cut = left_take;
                break;
            }
        }

        if (R - step >= L) {
            from_right[R - step] = !is_max;
            if (ask(from_right) != is_max) {
                from_right[R - step] = is_max;
                right_take = R - step;
            }

            vector<int> check = from_right;
            for (int j = L; j <= R - step - 1; ++j) check[j] = !is_max;

            if (ask(check) == is_max) {
                cut = right_take - 1;
                break;
            }
        }
    }

    vector<int> left_defaults = neutral;
    vector<int> right_defaults = neutral;

    for (int i = cut + 1; i <= R; ++i) left_defaults[i] = !is_max;
    for (int i = L; i <= cut; ++i) right_defaults[i] = !is_max;

    Node* left = build(L, cut, left_defaults);
    Node* right = build(cut + 1, R, right_defaults);
    return new Node(is_max, left, right);
}

int main() {
    int T = read_int();
    while (T--) {
        N = read_int();

        vector<int> defaults(N + 1, 0);
        Node* root = build(1, N, defaults);

        cout << "!" << endl;

        while (true) {
            int first = read_int();
            if (first == 0) break;

            vector<int> x(N + 1);
            x[1] = first;
            for (int i = 2; i <= N; ++i) x[i] = read_int();

            cout << root->eval(x) << endl;
        }
    }
    return 0;
}