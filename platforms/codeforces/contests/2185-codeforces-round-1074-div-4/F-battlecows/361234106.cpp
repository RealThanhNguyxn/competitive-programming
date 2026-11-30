#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, q;
        cin >> n >> q;
        int N = 1 << n;

        vector<int> a(N + 1);
        for (int i = 1; i <= N; i++) cin >> a[i];

        // seg tree for XOR, 1-indexed nodes, leaves at base..base+N-1
        int base = N;
        vector<int> seg(2 * N, 0);

        for (int i = 1; i <= N; i++) seg[base + (i - 1)] = a[i];
        for (int i = base - 1; i >= 1; i--) seg[i] = seg[2 * i] ^ seg[2 * i + 1];

        while (q--) {
            int b, c;
            cin >> b >> c;
            int delta = a[b] ^ c;

            int node = 1;
            int L = 1, R = N;
            int size = N;

            long long idx_from_bottom = 0;

            while (size > 1) {
                int half = size >> 1;
                int mid = L + half - 1;

                bool inLeft = (b <= mid);

                int leftNode = node * 2;
                int rightNode = node * 2 + 1;

                int lx = seg[leftNode] ^ (inLeft ? delta : 0);
                int rx = seg[rightNode] ^ (!inLeft ? delta : 0);

                bool leftWins = (lx >= rx); // tie -> left wins

                // If b is in the winning side, it gets shifted upward by half
                if (inLeft) {
                    if (leftWins) idx_from_bottom += half;
                    node = leftNode;
                    R = mid;
                } else {
                    if (!leftWins) idx_from_bottom += half;
                    node = rightNode;
                    L = mid + 1;
                }

                size = half;
            }

            long long cows_above = (N - 1) - idx_from_bottom;
            cout << cows_above << "\n";
        }
    }
    return 0;
}
