#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        map<int,int> mp;
        for (int i = 0; i < n; i++) {
            int x; cin >> x; mp[x]++;
        }
        bool ok = false;
        if (mp.size() == 1) ok = true;
        else if (mp.size() == 2) {
            auto it = mp.begin();
            int c1 = it->second; ++it;
            int c2 = it->second;
            if (n % 2 == 0) ok = (c1 == c2);
            else ok = (abs(c1 - c2) == 1);
        } else ok = false;
        cout << (ok ? "Yes\n" : "No\n");
    }
    return 0;
}