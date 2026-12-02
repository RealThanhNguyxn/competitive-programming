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
    int X;
    if (!(cin >> n >> X)) {
        return 0;
    }
    vector<vector<long long>> buckets(X + 1);
    long long baseProfit = 0;
    for (int i = 0; i < n; i++) {
        long long v;
        long long a;
        cin >> v >> a;
        if (a == 0) {
            baseProfit += v;
        } else if (a >= 1 && a <= X) {
            buckets[(int)a].push_back(v);
        }
    }
    const long long NEG = -1;
    vector<long long> dp(X + 1, NEG);
    dp[0] = 0;
    for (int a = 1; a <= X; a++) {
        vector<long long> &b = buckets[a];
        if (b.empty()) {
            continue;
        }
        sort(b.begin(), b.end());
        int limit = X / a;
        int take = (int)b.size();
        if (take > limit) {
            take = limit;
        }
        for (int k = 0; k < take; k++) {
            long long v = b[b.size() - 1 - k];
            for (int w = X; w >= a; w--) {
                if (dp[w - a] != NEG) {
                    long long cand = dp[w - a] + v;
                    if (cand > dp[w]) {
                        dp[w] = cand;
                    }
                }
            }
        }
    }
    if (dp[X] == NEG) {
        cout << "Got caught!" << "\n";
    } else {
        cout << (dp[X] + baseProfit) << "\n";
    }   
    return 0;
}
