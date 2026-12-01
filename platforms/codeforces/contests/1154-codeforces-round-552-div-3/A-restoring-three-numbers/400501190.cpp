#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<long long> x(4);
    for (int i = 0; i < 4; i++) cin >> x[i];
    sort(x.begin(), x.end());
    long long s = x[3];
    cout << s - x[0] << " " << s - x[1] << " " << s - x[2] << "\n";
    return 0;
}