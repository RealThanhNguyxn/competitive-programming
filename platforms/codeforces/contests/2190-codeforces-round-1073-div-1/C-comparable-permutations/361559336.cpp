#include <bits/stdc++.h>
using namespace std;

static inline int ask(int i, int j) {
    cout << "? " << i << " " << j << endl; // endl = '\n' + flush
    int ans;
    if (!(cin >> ans)) exit(0);
    if (ans == -1) exit(0);
    return ans; // 1 if p[i] < p[j], else 0
}

static void solve_one() {
    int n;
    cin >> n;

    // val[i] = (p[i] < p[i+1]) for i in [1..n-1]
    vector<int> val(n + 2, 0);
    val[n] = 1;

    int j = -1; // will be i = k-1 (k = last local maximum)
    for (int i = n - 1; i >= 1; --i) {
        val[i] = ask(i, i + 1);
        if (val[i] && !val[i + 1]) { // ... < then not-<  => peak at i+1
            j = i;
            break;
        }
    }

    if (j == -1) {
        cout << "! -1" << endl;
        return;
    }

    // In suffix [j+1..n], find end of decreasing part.
    int k = j + 1;
    while (!val[k + 1]) k++; // while p[k+1] >= p[k+2] (actually >, permutation)

    // Now [j+1..k] is decreasing, [k+1..n] is increasing.
    // Merge them (reverse the decreasing part) to get indices in ascending value order.
    vector<int> order;
    order.reserve(n - j);

    int L = k, R = k + 1;
    while (L > j && R <= n) {
        if (ask(L, R)) order.push_back(L--);
        else order.push_back(R++);
    }
    while (L > j) order.push_back(L--);
    while (R <= n) order.push_back(R++);

    // Find first element in 'order' with value > p[j] (lower_bound by comparisons).
    int lo = 0, hi = (int)order.size() - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (ask(j, order[mid])) hi = mid - 1; // p[j] < p[order[mid]]
        else lo = mid + 1;
    }
    // lo is the first position where p[order[lo]] > p[j]
    // (exists because j = k-1 and p[k] > p[j])
    int pos = lo;

    vector<int> res(n + 1);
    iota(res.begin(), res.end(), 0);

    res[j] = order[pos];
    order[pos] = j;

    for (int idx = j + 1; idx <= n; ++idx) {
        res[idx] = order[idx - (j + 1)];
    }

    cout << "! ";
    for (int i = 1; i <= n; i++) cout << res[i] << (i == n ? '\n' : ' ');
    cout << flush;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve_one();
    return 0;
}
