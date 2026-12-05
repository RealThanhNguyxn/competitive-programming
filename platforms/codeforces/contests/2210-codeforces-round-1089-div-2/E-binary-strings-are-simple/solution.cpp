#include <bits/stdc++.h>
using namespace std;

static int ask_parity(int l, int r) {
    // Query an even-length segment [l, r].
    // Returns parity of number of ones in that segment.
    cout << "? " << l << " " << r << endl;
    int x;
    cin >> x;
    if (x == -1) exit(0);

    int len = r - l + 1;
    // x = f(l,r) = len / gcd(len, ones)
    // so len / x = gcd(len, ones), whose parity equals parity(ones) when len is even
    return (len / x) & 1;
}

static int make_guess(const string &s) {
    cout << "! " << s << endl;
    int ok;
    cin >> ok;
    if (ok == -1) exit(0);
    return ok;
}

void solve() {
    int n;
    cin >> n;

    // Graph on prefix nodes 0..n.
    // Edge (u, v, w): pref[u] ^ pref[v] = w
    vector<vector<pair<int,int>>> g(n + 1);

    for (int i = 2; i <= n; i++) {
        int left_anchor = i & 1;                  // 0 if i even, 1 if i odd
        int right_anchor = ((n & 1) == (i & 1)) ? n : (n - 1);

        int dist_left = i - left_anchor;         // segment [left_anchor+1, i]
        int dist_right = right_anchor - i;       // segment [i+1, right_anchor]

        if (dist_left > dist_right) {
            int p = ask_parity(left_anchor + 1, i);
            g[left_anchor].push_back({i, p});
            g[i].push_back({left_anchor, p});
        } else {
            int p = ask_parity(i + 1, right_anchor);
            g[i].push_back({right_anchor, p});
            g[right_anchor].push_back({i, p});
        }
    }

    vector<int> pref(n + 1, -1);
    queue<int> q;

    // pref[0] is truly 0.
    pref[0] = 0;
    q.push(0);

    // We don't know pref[1]; set it to 0.
    // This chooses one of the two complementary solutions.
    pref[1] = 0;
    q.push(1);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (auto [v, w] : g[u]) {
            if (pref[v] == -1) {
                pref[v] = pref[u] ^ w;
                q.push(v);
            }
        }
    }

    string s;
    s.reserve(n);
    for (int i = 1; i <= n; i++) {
        int bit = pref[i] ^ pref[i - 1];
        s.push_back(char('0' + bit));
    }

    if (make_guess(s)) return;

    for (char &c : s) c = (c == '0' ? '1' : '0');
    make_guess(s);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}