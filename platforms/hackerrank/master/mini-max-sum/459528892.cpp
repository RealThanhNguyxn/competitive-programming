#include <bits/stdc++.h>
using namespace std;

void miniMaxSum(vector<int> arr) {
    long long total = 0;
    int mn = INT_MAX, mx = INT_MIN;

    for (int x : arr) {
        total += x;
        mn = min(mn, x);
        mx = max(mx, x);
    }

    cout << (total - mx) << " " << (total - mn) << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> arr(5);
    for (int i = 0; i < 5; i++) cin >> arr[i];

    miniMaxSum(arr);
    return 0;
}
