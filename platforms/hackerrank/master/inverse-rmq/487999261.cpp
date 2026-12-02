#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int m = 2 * n - 1;
    vector<long long> a(m);
    for (int i = 0; i < m; i++) {
        cin >> a[i];
    }
    vector<long long> sorted = a;
    sort(sorted.begin(), sorted.end());
    vector<long long> vals;
    vector<int> cnts;
    for (int i = 0; i < m; i++) {
        if (i == 0 || sorted[i] != sorted[i - 1]) {
            vals.push_back(sorted[i]);
            cnts.push_back(1);
        } else {
            cnts.back()++;
        }
    }
    bool ok = ((int)vals.size() == n);
    int k = 0;
    while ((1 << k) < n) {
        k++;
    }
    vector<long long> leaf(n, 0);
    vector<vector<int>> heaps(k + 1);
    if (ok) {
        heaps[k].push_back(0);
        for (int j = 0; j < n && ok; j++) {
            int t = cnts[j] - 1;
            if (t < 0 || t > k || heaps[t].empty()) {
                ok = false;
                break;
            }
            pop_heap(heaps[t].begin(), heaps[t].end());
            int start = -heaps[t].back();
            heaps[t].pop_back();
            leaf[start] = vals[j];
            for (int s = 0; s < t; s++) {
                heaps[s].push_back(-(start + (1 << s)));
                push_heap(heaps[s].begin(), heaps[s].end());
            }
        }
    }
    if (!ok) {
        cout << "NO\n";
    } else {
        vector<long long> seg(2 * n, 0);
        for (int i = 0; i < n; i++) {
            seg[n + i] = leaf[i];
        }
        for (int i = n - 1; i >= 1; i--) {
            seg[i] = min(seg[2 * i], seg[2 * i + 1]);
        }
        cout << "YES\n";
        for (int i = 1; i <= m; i++) {
            if (i > 1) {
                cout << " ";
            }
            cout << seg[i];
        }
        cout << "\n";
    }   
    return 0;
}
