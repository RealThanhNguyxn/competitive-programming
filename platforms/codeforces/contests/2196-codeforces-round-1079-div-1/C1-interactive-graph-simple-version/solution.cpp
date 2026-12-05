#include <bits/stdc++.h>
using namespace std;

static vector<int> ask(int k) {
    cout << "? " << k << '\n' << flush;
    int q;
    if (!(cin >> q)) exit(0);
    if (q == -1) exit(0);
    vector<int> path(q);
    for (int i = 0; i < q; i++) cin >> path[i];
    return path; // 1-indexed vertices as in interaction
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    const int LIM = (1 << 30);

    while (T--) {
        int n;
        cin >> n;

        vector<pair<int,int>> edges;

        for (int u = 1; u <= n; u++) {
            int prev = -1; // last found neighbor of u

            while (true) {
                int l = 1, r = LIM;

                // lower_bound for the first k where:
                // path doesn't exist OR first vertex > u OR (first==u and second vertex > prev)
                while (l <= r) {
                    int mid = l + (r - l) / 2;
                    auto path = ask(mid);

                    if (!path.empty() && path[0] < u) {
                        l = mid + 1;
                        continue;
                    }

                    bool good = false;
                    if (path.empty()) good = true;
                    else if (path[0] > u) good = true;
                    else if ((int)path.size() > 1 && path[1] > prev) good = true;

                    if (good) r = mid - 1;
                    else l = mid + 1;
                }

                auto path = ask(l);
                if ((int)path.size() > 1 && path[0] == u) {
                    edges.emplace_back(path[0], path[1]);
                    prev = path[1];
                } else {
                    break;
                }
            }
        }

        cout << "! " << edges.size() << '\n';
        for (auto [a, b] : edges) {
            cout << a << ' ' << b << '\n';
        }
        cout << flush;
    }
    return 0;
}
