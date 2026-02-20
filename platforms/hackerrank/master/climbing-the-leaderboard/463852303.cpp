#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> ranked(n);
    for (int i = 0; i < n; i++) {
        cin >> ranked[i];
    }

    int m;
    cin >> m;
    vector<int> player(m);
    for (int i = 0; i < m; i++) {
        cin >> player[i];
    }

    // Remove duplicates
    vector<int> uniqueRank;
    uniqueRank.reserve(n);
    uniqueRank.push_back(ranked[0]);

    for (int i = 1; i < n; i++) {
        if (ranked[i] != ranked[i-1]) {
            uniqueRank.push_back(ranked[i]);
        }
    }

    int idx = uniqueRank.size() - 1;
    for (int i = 0; i < m; i++) {
        int score = player[i];
        
        // Move idx up while player score is >= current ranked score
        while (idx >= 0 && score >= uniqueRank[idx]) {
            idx--;
        }
        
        // idx+1 is the number of ranked scores strictly greater than score
        cout << (idx + 2) << "\n";
    }

    return 0;
}
