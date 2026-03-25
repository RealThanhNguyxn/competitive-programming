#include <bits/stdc++.h>
using namespace std;

int ask(int i, int j) {
    cout << "? " << i << ' ' << j << endl;
    cout.flush();

    int x;
    cin >> x;
    if (x == -1) exit(0);
    return x;
}

void answer(int k) {
    cout << "! " << k << endl;
    cout.flush();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        // Triangle on 1,2,3
        if (ask(1, 2) == 1) {
            answer(1);
            continue;
        }
        if (ask(2, 3) == 1) {
            answer(2);
            continue;
        }
        if (ask(1, 3) == 1) {
            answer(1);
            continue;
        }

        bool found = false;

        // Disjoint pairs: (4,5), (6,7), ...
        for (int i = 4; i <= 2 * n - 2; i += 2) {
            if (ask(i, i + 1) == 1) {
                answer(i);
                found = true;
                break;
            }
        }

        if (!found) {
            // All answers were 0, so index 2n must be zero
            answer(2 * n);
        }
    }

    return 0;
}