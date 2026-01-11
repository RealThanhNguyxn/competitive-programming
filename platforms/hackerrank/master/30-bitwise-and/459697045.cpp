#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N, K;
        cin >> N >> K;

        // Best possible < K is either K-1 (if achievable) else K-2
        int candidate = K - 1;

        // If setting (K-1) is possible: there exist a,b <= N such that a&b = K-1
        // Condition: (K-1) | K <= N
        if ( ((candidate | K) <= N) ) {
            cout << candidate << "\n";
        } else {
            cout << candidate - 1 << "\n"; // i.e. K-2
        }
    }
    return 0;
}
