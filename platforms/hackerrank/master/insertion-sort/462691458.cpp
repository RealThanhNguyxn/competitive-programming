#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;
    Fenwick(int n=0): n(n), bit(n+1, 0) {}
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) bit[i] += v;
    }
    long long sumPrefix(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
};

long long countShiftsInsertionSort(const vector<int>& a) {
    int n = (int)a.size();

    // Coordinate compression (handles duplicates)
    vector<int> xs = a;
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());

    Fenwick fw((int)xs.size());
    long long inv = 0;

    // Count inversions: scan from right, count smaller elements seen so far
    for (int i = n - 1; i >= 0; --i) {
        int idx = int(lower_bound(xs.begin(), xs.end(), a[i]) - xs.begin()) + 1; // 1-indexed
        inv += fw.sumPrefix(idx - 1); // strictly smaller -> a[i] > a[j]
        fw.add(idx, 1);
    }
    return inv;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    while (q--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        cout << countShiftsInsertionSort(a) << "\n";
    }
    return 0;
}
