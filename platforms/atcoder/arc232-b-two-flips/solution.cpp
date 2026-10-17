#include <bits/stdc++.h>
using namespace std;

void solve() {
    int N;
    cin >> N;

    vector<int> A(N), B(N);
    int V = 2 * N + 1;

    // Each edge has two incidence nodes: 2*i at A[i],
    // and 2*i+1 at B[i].
    vector<int> head(V, -1), nxt(2 * N, -1);

    for (int i = 0; i < N; ++i) {
        cin >> A[i] >> B[i];

        int u = 2 * i;
        int v = 2 * i + 1;

        nxt[u] = head[A[i]];
        head[A[i]] = u;

        nxt[v] = head[B[i]];
        head[B[i]] = v;
    }

    // State 2*i: A[i] -> B[i]
    // State 2*i+1: B[i] -> A[i]
    int start = 1; // B[0] -> A[0]
    int target = 2; // A[1] -> B[1]

    vector<int> dist(2 * N, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    int ans = -1;

    while (!q.empty()) {
        int s = q.front();
        q.pop();

        if (s == target) {
            ans = dist[s];
            break;
        }

        int i = s / 2;
        int dir = s % 2;

        int curVertex = (dir == 0 ? B[i] : A[i]);

        int cur = head[curVertex];
        int prev = -1;

        while (cur != -1) {
            int nextNode = nxt[cur];
            int j = cur / 2;

            if (j == i) {
                // Cannot immediately reverse the same card.
                prev = cur;
            } else {
                // Remove this incidence from the unvisited list.
                if (prev == -1)
                    head[curVertex] = nextNode;
                else
                    nxt[prev] = nextNode;

                // Leave curVertex through card j.
                int nextDir = (A[j] == curVertex ? 0 : 1);
                int ns = 2 * j + nextDir;

                if (dist[ns] == -1) {
                    dist[ns] = dist[s] + 1;
                    q.push(ns);
                }
            }

            cur = nextNode;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
        solve();

    return 0;
}
