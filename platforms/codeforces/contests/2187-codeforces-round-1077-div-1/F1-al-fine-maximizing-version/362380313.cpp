#include <bits/stdc++.h>
using namespace std;

static inline int my_min(int a, int b) { return a < b ? a : b; }
static inline int my_max(int a, int b) { return a > b ? a : b; }

void solve_one() {
    int n;
    cin >> n;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    vector<int> pos(n + 1), c(n + 1), R(n + 2, 0);
    for (int i = 1; i <= n; i++) pos[b[i]] = i;
    for (int i = 1; i <= n; i++) c[i] = pos[a[i]];

    vector<int> mn(n + 2), mx(n + 2);

    // buckets[key] stores pairs (minPrefix, index) for right half, with same key = mx[j] - j
    // key range: [-n..n] shifted by +n => [0..2n]
    vector<vector<pair<int,int>>> buckets(2 * n + 5);
    vector<int> ptr(2 * n + 5, 0);

    auto work = [&](auto&& self, int l, int r) -> void {
        if (l >= r) return;
        int mid = (l + r) >> 1;
        self(self, l, mid);
        self(self, mid + 1, r);

        // suffix mn/mx on left
        mn[mid] = mx[mid] = c[mid];
        for (int i = mid - 1; i >= l; --i) {
            mn[i] = my_min(mn[i + 1], c[i]);
            mx[i] = my_max(mx[i + 1], c[i]);
        }

        // prefix mn/mx on right, and fill buckets by key = mx[j] - j + n
        mn[mid + 1] = mx[mid + 1] = c[mid + 1];
        buckets[mx[mid + 1] - (mid + 1) + n].push_back({mn[mid + 1], mid + 1});

        for (int j = mid + 2; j <= r; ++j) {
            mn[j] = my_min(mn[j - 1], c[j]);
            mx[j] = my_max(mx[j - 1], c[j]);
            buckets[mx[j] - j + n].push_back({mn[j], j});
        }

        // try all i on left as segment start, only when c[i] becomes new minimum on [i..mid]
        for (int i = mid; i >= l; --i) {
            if (mn[i] != mn[i + 1]) { // implies mn[i] == c[i] and c[i] < mn[i+1]
                // Case 1: max is on left => j = i + mx[i] - mn[i]
                int j = i + mx[i] - mn[i];
                if (j > mid && j <= r && mn[j] > mn[i] && mx[j] < mx[i]) {
                    R[i] = max(R[i], j);
                }

                // Case 2: max is on right
                // Need mx[j] - j == mn[i] - i  => key = mn[i] - i + n
                int key = mn[i] - i + n;

                // buckets[key] has minPrefix non-increasing as index increases
                while (ptr[key] < (int)buckets[key].size() && buckets[key][ptr[key]].first > mn[i]) {
                    ++ptr[key];
                }
                if (ptr[key] > 0) {
                    int k = buckets[key][ptr[key] - 1].second; // largest j with minPrefix > mn[i]
                    if (mx[k] > mx[i]) R[i] = max(R[i], k);
                }
            }
        }

        // clear buckets used by right half
        for (int j = mid + 1; j <= r; ++j) {
            int key = mx[j] - j + n;
            buckets[key].clear();
            ptr[key] = 0;
        }
    };

    work(work, 1, n);

    // compute max nesting depth among segments [i..R[i]]
    stack<int> st;
    int best = 0;
    for (int i = 1; i <= n; i++) {
        while (!st.empty() && st.top() <= i) st.pop();
        if (R[i]) {
            st.push(R[i]);
            best = max(best, (int)st.size());
        }
    }
    cout << (best + 1) << "\n"; // +1 for root 0
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve_one();
    return 0;
}
