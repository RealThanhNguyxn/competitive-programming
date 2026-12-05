#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long r;
    cin >> n >> r;

    vector<long long> d(n);
    for (int i = 0; i < n; i++) cin >> d[i];

    long long closePairs = 0;
    int j = 0;

    for (int i = 0; i < n; i++) {
        if (j < i + 1) j = i + 1;
        while (j < n && d[j] - d[i] <= r) j++;
        // now j is first index where d[j]-d[i] > r (or j==n)
        closePairs += (long long)(j - i - 1);
    }

    long long totalPairs = 1LL * n * (n - 1) / 2;
    cout << (totalPairs - closePairs) << "\n";
    return 0;
}
