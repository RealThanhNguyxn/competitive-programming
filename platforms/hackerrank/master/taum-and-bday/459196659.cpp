#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long b, w;
        long long bc, wc, z;
        cin >> b >> w;
        cin >> bc >> wc >> z;

        long long costB = min(bc, wc + z);
        long long costW = min(wc, bc + z);

        cout << b * costB + w * costW << "\n";
    }
    return 0;
}
