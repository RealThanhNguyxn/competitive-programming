#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];

    int Q;
    cin >> Q;
    while (Q--) {
        int x, y;
        cin >> x >> y;

        if (x == y) {
            cout << (A[x] % 2 == 0 ? "Even\n" : "Odd\n");
            continue;
        }

        if (A[x] % 2 == 1) {
            cout << "Odd\n";
        } else {
            // A[x] even
            cout << (A[x + 1] == 0 ? "Odd\n" : "Even\n");
        }
    }
    return 0;
}
