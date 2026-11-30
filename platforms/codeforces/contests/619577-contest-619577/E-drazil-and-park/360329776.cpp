#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long maxA, maxB, best;
};

struct SegTree {
    int n, size;
    const long long NEG = -(long long)4e18;
    vector<Node> st;

    SegTree() : n(0), size(0) {}

    static Node mergeNode(const Node &L, const Node &R) {
        const long long NEG = -(long long)4e18;
        if (L.maxA <= NEG/2) return R;
        if (R.maxA <= NEG/2) return L;
        Node res;
        res.maxA = max(L.maxA, R.maxA);
        res.maxB = max(L.maxB, R.maxB);
        res.best = max({L.best, R.best, L.maxA + R.maxB});
        return res;
    }

    void build(const vector<long long> &A, const vector<long long> &B) {
        n = (int)A.size() - 1; // 1-based
        size = 1;
        while (size < n) size <<= 1;
        st.assign(2 * size, Node{NEG, NEG, NEG});

        for (int i = 1; i <= n; i++) {
            st[size + (i - 1)] = Node{A[i], B[i], NEG};
        }
        for (int i = size - 1; i >= 1; i--) {
            st[i] = mergeNode(st[i << 1], st[i << 1 | 1]);
        }
    }

    Node query(int l, int r) { // 1-based inclusive
        const long long NEG = -(long long)4e18;
        Node left{NEG, NEG, NEG}, right{NEG, NEG, NEG};
        int L = l - 1 + size;
        int R = r - 1 + size;
        while (L <= R) {
            if (L & 1) left = mergeNode(left, st[L++]);
            if (!(R & 1)) right = mergeNode(st[R--], right);
            L >>= 1; R >>= 1;
        }
        return mergeNode(left, right);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> d(n + 1), h(n + 1);
    for (int i = 1; i <= n; i++) cin >> d[i];
    for (int i = 1; i <= n; i++) cin >> h[i];

    long long C = 0;
    for (int i = 1; i <= n; i++) C += d[i];

    int N = 2 * n;

    // prefix positions P[1..2n]
    vector<long long> P(N + 1, 0);
    for (int i = 2; i <= n; i++) P[i] = P[i - 1] + d[i - 1];
    for (int i = n + 1; i <= N; i++) P[i] = P[i - n] + C;

    // heights duplicated
    vector<long long> H(N + 1, 0);
    for (int i = 1; i <= N; i++) H[i] = h[(i - 1) % n + 1];

    // A,B arrays
    vector<long long> A(N + 1), B(N + 1);
    for (int i = 1; i <= N; i++) {
        A[i] = 2LL * H[i] - P[i];
        B[i] = 2LL * H[i] + P[i];
    }

    SegTree seg;
    seg.build(A, B);

    while (m--) {
        int a, b;
        cin >> a >> b;

        int forbLen;
        if (a <= b) forbLen = b - a + 1;
        else forbLen = (n - a + 1) + b;

        int safeLen = n - forbLen; // guaranteed >= 2

        int start = b + 1;
        if (start == n + 1) start = 1;

        int L = start;
        int R = start + safeLen - 1; // in [1..2n]

        cout << seg.query(L, R).best << "\n";
    }

    return 0;
}
