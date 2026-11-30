#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        string a, b;
        cin >> n >> a >> b;

        int bal = 0;
        int mixedParity = 0;
        bool ok = true;

        for (int i = 0; i < n; i++) {
            if (a[i] == '(' && b[i] == '(') {
                bal++;
            } 
            else if (a[i] == ')' && b[i] == ')') {
                bal--;

                if (bal < 0) ok = false;

                // Một block kết thúc, số mixed trong block phải chẵn.
                if (bal == 0) {
                    if (mixedParity) ok = false;
                    mixedParity = 0;
                }
            } 
            else {
                // mixed: () hoặc )(
                if (bal == 0) ok = false;
                mixedParity ^= 1;
            }
        }

        if (bal != 0) ok = false;

        cout << (ok ? "YES" : "NO") << '\n';
    }

    return 0;
}