#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<vector<int>> op(n, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) cin >> op[i][j];

        int S = 0;

        // Row / column permutations (Latin square properties).
        bool rowsPerm = true, colsPerm = true;
        vector<int> seen(n);
        for (int i = 0; i < n && rowsPerm; i++) {
            fill(seen.begin(), seen.end(), 0);
            for (int j = 0; j < n; j++) {
                int v = op[i][j];
                if (v < 0 || v >= n || seen[v]) { rowsPerm = false; break; }
                seen[v] = 1;
            }
        }
        for (int j = 0; j < n && colsPerm; j++) {
            fill(seen.begin(), seen.end(), 0);
            for (int i = 0; i < n; i++) {
                int v = op[i][j];
                if (v < 0 || v >= n || seen[v]) { colsPerm = false; break; }
                seen[v] = 1;
            }
        }
        bool quasigroup = rowsPerm && colsPerm;
        if (quasigroup) S += 1;

        // Two-sided identity.
        int e = -1;
        for (int cand = 0; cand < n; cand++) {
            bool ok = true;
            for (int x = 0; x < n; x++) {
                if (op[cand][x] != x || op[x][cand] != x) { ok = false; break; }
            }
            if (ok) { e = cand; break; }
        }
        bool hasIdentity = (e != -1);

        bool loop = quasigroup && hasIdentity;
        if (loop) S += 2;

        // Associativity.
        bool semigroup = true;
        for (int x = 0; x < n && semigroup; x++)
            for (int y = 0; y < n && semigroup; y++)
                for (int z = 0; z < n; z++) {
                    if (op[op[x][y]][z] != op[x][op[y][z]]) { semigroup = false; break; }
                }
        if (semigroup) S += 4;

        bool monoid = semigroup && hasIdentity;
        if (monoid) S += 8;

        bool group = false;
        if (monoid) {
            group = true;
            for (int x = 0; x < n && group; x++) {
                bool hasInv = false;
                for (int y = 0; y < n; y++) {
                    if (op[x][y] == e && op[y][x] == e) { hasInv = true; break; }
                }
                if (!hasInv) group = false;
            }
        }
        if (group) S += 16;

        bool abelian = false;
        if (group) {
            abelian = true;
            for (int x = 0; x < n && abelian; x++)
                for (int y = 0; y < n; y++) {
                    if (op[x][y] != op[y][x]) { abelian = false; break; }
                }
        }
        if (abelian) S += 32;

        // Rack: left self-distributivity + rows are permutations.
        bool rack = rowsPerm;
        for (int x = 0; x < n && rack; x++)
            for (int y = 0; y < n && rack; y++)
                for (int z = 0; z < n; z++) {
                    if (op[x][op[y][z]] != op[op[x][y]][op[x][z]]) { rack = false; break; }
                }
        if (rack) S += 64;

        bool quandle = rack;
        for (int x = 0; x < n && quandle; x++) {
            if (op[x][x] != x) quandle = false;
        }
        if (quandle) S += 128;

        cout << S << "\n";
    }
    return 0;
}
