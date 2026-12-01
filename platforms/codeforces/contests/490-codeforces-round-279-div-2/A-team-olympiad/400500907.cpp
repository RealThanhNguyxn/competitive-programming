#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> v1, v2, v3;
    for (int i = 1; i <= n; i++) {
        int t;
        cin >> t;
        if (t == 1) v1.push_back(i);
        else if (t == 2) v2.push_back(i);
        else v3.push_back(i);
    }
    int w = min({(int)v1.size(), (int)v2.size(), (int)v3.size()});
    cout << w << "\n";
    for (int i = 0; i < w; i++) {
        cout << v1[i] << " " << v2[i] << " " << v3[i] << "\n";
    }
    return 0;
}