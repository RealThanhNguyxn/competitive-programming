#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        int N = n + m;

        vector<unsigned char> hasA(N + 1, 0);
        vector<int> uniqA;
        uniqA.reserve(n);

        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            if (!hasA[x]) {
                hasA[x] = 1;
                uniqA.push_back(x);
            }
        }

        // Compute L = lcm(all distinct a), but cap at N+1 (meaning "too large")
        long long L = 1;
        for (int x : uniqA) {
            long long g = std::gcd(L, (long long)x);
            __int128 cand = (__int128)(L / g) * x;
            if (cand > N) {
                L = (long long)N + 1;
                break;
            }
            L = (long long)cand;
        }

        // divSome[v] = exists x in A s.t. x | v
        vector<unsigned char> divSome(N + 1, 0);
        for (int x : uniqA) {
            for (int j = x; j <= N; j += x) divSome[j] = 1;
        }

        long long Aonly = 0, Bonly = 0, Both = 0;

        for (int i = 0; i < m; i++) {
            int y;
            cin >> y;

            if (L <= N && (y % L == 0)) {
                Aonly++;
            } else if (!divSome[y]) {
                Bonly++;
            } else {
                Both++;
            }
        }

        bool aliceWins = (Aonly + (Both & 1LL) > Bonly);
        cout << (aliceWins ? "Alice\n" : "Bob\n");
    }
    return 0;
}