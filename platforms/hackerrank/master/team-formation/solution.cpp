#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    int t;
    if (scanf("%d", &t) != 1) {
        return 0;
    }
    for (int tc = 0; tc < t; tc++) {
        int n;
        scanf("%d", &n);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &a[i]);
        }
        if (n == 0) {
            printf("0\n");
            continue;
        }
        sort(a.begin(), a.end());
        vector<int> vals;
        vector<int> cnts;
        for (int i = 0; i < n; i++) {
            if (!vals.empty() && vals.back() == a[i]) {
                cnts.back()++;
            } else {
                vals.push_back(a[i]);
                cnts.push_back(1);
            }
        }
        auto feasible = [&](int L) -> bool {
            int m = (int)vals.size();
            int i = 0;
            vector<long long> born;
            while (i < m) {
                int j = i;
                while (j + 1 < m && vals[j + 1] == vals[j] + 1) {
                    j++;
                }
                int k = j - i + 1;
                born.assign(k, 0);
                long long shortWindow = 0;
                long long prevC = 0;
                for (int s = 0; s < k; s++) {
                    long long c = cnts[i + s];
                    if (shortWindow > c) {
                        return false;
                    }
                    long long safeBefore = prevC - shortWindow;
                    long long slots = c - shortWindow;
                    long long extendedSafe = min(safeBefore, slots);
                    born[s] = slots - extendedSafe;
                    shortWindow += born[s];
                    if (s - L + 1 >= 0) {
                        shortWindow -= born[s - L + 1];
                    }
                    prevC = c;
                }
                if (shortWindow != 0) {
                    return false;
                }
                i = j + 1;
            }
            return true;
        };
        int lo = 1;
        int hi = n;
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (feasible(mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        printf("%d\n", lo);
    }   
    return 0;
}
