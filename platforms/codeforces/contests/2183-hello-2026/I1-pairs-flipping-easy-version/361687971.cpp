#include <bits/stdc++.h>
using namespace std;

static inline void flipChar(char &c) { c = (c == '0' ? '1' : '0'); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        int halfOps = n / 2;
        vector<int> ops(halfOps + 1, 0); // ops[len] = l (1-indexed), or 0

        auto apply = [&](int len) {
            int l = ops[len];
            if (l == 0) return;
            int i = l - 1;      // 0-based
            int j = i + len;    // 0-based
            flipChar(s[i]);
            flipChar(s[j]);
        };

        auto solvePartially = [&](int L, int R) {
            vector<pair<int,int>> st;
            int l = L, r = R;
            while (l < r) {
                st.push_back({l, r});
                ++l; --r;
            }
            int x = -1;
            if (l == r && s[l] == '1') x = l;

            while (!st.empty()) {
                auto [a, b] = st.back();
                st.pop_back();
                int len = b - a;

                if (s[a] == s[b]) {
                    if (s[a] == '1') {
                        ops[len] = a + 1; // 1-indexed
                        apply(len);
                    }
                } else {
                    if (x != -1) {
                        ops[len] = x + 1; // 1-indexed
                        apply(len);
                    }
                    x = (s[a] == '1') ? a : b;
                }
            }
        };

        auto solveCompletely = [&](int l, int r) {
            int x = -1; // one "unmatched 1" outside the current interval
            while (l <= r) {
                int len = r - l;

                if (s[l] == s[r]) {
                    if (s[l] == '1' && len > 0) {
                        ops[len] = l + 1;
                        apply(len);
                    }
                    ++l; --r;
                    continue;
                }

                if (x != -1) {
                    if (x < l) {
                        if (x + len >= l) {
                            ops[len] = x + 1;
                            apply(len);
                        }
                    } else if (x > r) {
                        if (x - len <= r) {
                            ops[len] = (x - len) + 1; // 0-based -> 1-based
                            apply(len);
                        }
                    }
                }

                x = (s[l] == '1') ? l : r;
                ++l; --r;
            }
        };

        // Follow editorial: if n even, ignore the last character (it can add at most +1 ones)
        int mid = (n - 1) / 2;

        // Left part: [0 .. mid-1]
        solvePartially(0, mid - 1);

        // Right part:
        if (n % 2 == 1) {
            solveCompletely(mid, n - 1);
        } else {
            solveCompletely(mid, n - 2);
        }

        for (int i = 1; i <= halfOps; i++) {
            cout << ops[i] << (i == halfOps ? '\n' : ' ');
        }
    }
    return 0;
}
