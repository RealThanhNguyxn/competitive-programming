#include <bits/stdc++.h>
using namespace std;

static inline int ask(const vector<int>& idx) {
    cout << "? " << idx.size();
    for (int x : idx) cout << ' ' << x;
    cout << endl; // flush

    int res;
    cin >> res;
    if (res == -1) exit(0);
    return res;
}

// Returns true iff the queried set contains all 3 special positions.
static inline bool contains_all_three(const vector<int>& idx) {
    int res = ask(idx);
    return ((res ^ (int)idx.size()) & 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        int N = 2 * n + 1;

        auto make_prefix = [&](int r) {
            vector<int> v;
            v.reserve(r);
            for (int i = 1; i <= r; ++i) v.push_back(i);
            return v;
        };

        auto make_suffix = [&](int l) {
            vector<int> v;
            v.reserve(N - l + 1);
            for (int i = l; i <= N; ++i) v.push_back(i);
            return v;
        };

        auto make_middle_query = [&](int l, int mid, int r) {
            vector<int> v;
            v.reserve(mid - l + 2);
            for (int i = l; i <= mid; ++i) v.push_back(i);
            v.push_back(r); // mid < r, so still distinct
            return v;
        };

        // 1) Find rightmost special position r:
        int lo = 1, hi = N;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (contains_all_three(make_prefix(mid))) hi = mid;
            else lo = mid + 1;
        }
        int r = lo;

        // 2) Find leftmost special position l:
        lo = 1, hi = N;
        while (lo < hi) {
            int mid = (lo + hi + 1) >> 1;
            if (contains_all_three(make_suffix(mid))) lo = mid;
            else hi = mid - 1;
        }
        int l = lo;

        // 3) Find middle special position m:
        lo = l, hi = r - 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (contains_all_three(make_middle_query(l, mid, r))) hi = mid;
            else lo = mid + 1;
        }
        int m = lo;

        cout << "! " << l << ' ' << m << ' ' << r << endl;
    }

    return 0;
}