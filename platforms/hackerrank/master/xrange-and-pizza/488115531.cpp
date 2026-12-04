#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    int m;
    if (!(cin >> n >> m)) return 0;
    // Slots are numbered clockwise from the top vertex. Vertex v sits at slot
    // (eps * v + p) mod n. Clockwise rotation by k: p += k.
    // Flip about axis k (k * pi / n clockwise from vertical): slot q -> k - q,
    // so (eps, p) -> (-eps, k - p).
    long long p = 0;
    bool flipped = false;
    for (int i = 0; i < m; i++) {
        int type;
        long long k;
        cin >> type >> k;
        if (type == 1) {
            p = (p + k) % n;
        } else {
            p = ((k - p) % n + n) % n;
            flipped = !flipped;
        }
    }
    if (!flipped) {
        long long answerK = (n - p) % n;
        cout << 1 << ' ' << answerK << "\n";
    } else {
        cout << 2 << ' ' << p % n << "\n";
    }
    return 0;
}
