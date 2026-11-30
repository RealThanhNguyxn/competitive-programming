#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int n;
set<int64> known;

// Adds f(x) to S, returns |S|.
int askI(int64 x) {
    cout << "I " << x << endl;
    int res;
    cin >> res;
    if (res == -1) exit(0);
    return res;
}

// Returns number of elements z in S with z >= y.
int askQ(int64 y) {
    cout << "Q " << y << endl;
    int res;
    cin >> res;
    if (res == -1) exit(0);
    return res;
}

// Count unknown elements in S with value >= x.
// We subtract elements we already know are in S.
int queryUnknown(int64 x) {
    int res = askQ(x);
    for (int64 v : known) {
        if (v >= x) --res;
    }
    return res;
}

// Binary-search the maximum unknown element in S.
// In this strategy, there is exactly one unknown element when this is called.
int64 guessValue() {
    int64 cur = 0;

    for (int bit = n - 1; bit >= 0; --bit) {
        int64 nxt = cur | (1LL << bit);
        if (queryUnknown(nxt) > 0) {
            cur = nxt;
        }
    }

    return cur;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        cin >> n;

        known.clear();

        cout << 0 << endl;      // initial a = 0
        known.insert(0);        // S initially contains 0

        int res1 = askI(0);
        int64 full = (1LL << n) - 1;

        if (res1 == 1) {
            // f(0) = 0, only possible for k = 1: x & c.
            // Insert f(full) = full & c = c.
            askI(full);

            int64 c = guessValue();

            cout << "A " << 1 << ' ' << c << endl;
            continue;
        }

        // Now S = {0, c}, and k is either 2 or 3.
        int64 c = guessValue();
        known.insert(c);

        if (c == full) {
            // OR with c=full:
            //   1 | c = full, already in S.
            // XOR with c=full:
            //   1 ^ c = full - 1, new.
            int res2 = askI(1);

            if (res2 != res1) {
                cout << "A " << 3 << ' ' << c << endl;
            } else {
                cout << "A " << 2 << ' ' << c << endl;
            }
        } else {
            // OR:
            //   full | c = full, so full is inserted.
            // XOR:
            //   full ^ c != full because c != 0.
            askI(full);

            if (queryUnknown(full) > 0) {
                cout << "A " << 2 << ' ' << c << endl;
            } else {
                cout << "A " << 3 << ' ' << c << endl;
            }
        }
    }

    return 0;
}