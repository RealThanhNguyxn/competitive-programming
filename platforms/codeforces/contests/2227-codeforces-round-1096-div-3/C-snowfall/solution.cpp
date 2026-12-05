#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> A, B, C, D;
        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            bool d2 = (x % 2 == 0), d3 = (x % 3 == 0);
            if (d2 && d3) A.push_back(x);
            else if (d2) B.push_back(x);
            else if (d3) C.push_back(x);
            else D.push_back(x);
        }
        for (int x : A) cout << x << ' ';
        for (int x : B) cout << x << ' ';
        for (int x : D) cout << x << ' ';
        for (int x : C) cout << x << ' ';
        cout << '\n';
    }
    return 0;
}
