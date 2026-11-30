#include <bits/stdc++.h>
using namespace std;

struct State {
    int next[10];
    int link;
    int len;
    int first_pos;
    long long occ;
    State() : link(-1), len(0), first_pos(0), occ(0) {
        fill(next, next + 10, -1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i], --a[i]; // to 0..m-1

    vector<State> st(2 * n + 5);
    int sz = 1, last = 0; // state 0 is root

    auto sa_extend = [&](int c, int pos) {
        int cur = sz++;
        st[cur] = State();
        st[cur].len = st[last].len + 1;
        st[cur].first_pos = pos;
        st[cur].occ = 1;

        int p = last;
        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = sz++;
                st[clone] = st[q];          // copy transitions, link, len, first_pos
                st[clone].len = st[p].len + 1;
                st[clone].occ = 0;          // clone doesn't represent a new end

                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    };

    for (int i = 1; i <= n; i++) sa_extend(a[i], i);

    // Topo sort states by len (counting sort)
    int maxLen = 0;
    for (int i = 0; i < sz; i++) maxLen = max(maxLen, st[i].len);
    vector<int> cnt(maxLen + 1, 0);
    for (int i = 0; i < sz; i++) cnt[st[i].len]++;
    for (int i = 1; i <= maxLen; i++) cnt[i] += cnt[i - 1];

    vector<int> order(sz);
    for (int i = sz - 1; i >= 0; i--) {
        order[--cnt[st[i].len]] = i;
    }

    // Accumulate occurrences in decreasing len
    for (int i = sz - 1; i > 0; i--) {
        int v = order[i];
        int p = st[v].link;
        if (p >= 0) st[p].occ += st[v].occ;
    }

    long long bestVal = 0;
    int bestState = 0;
    for (int v = 1; v < sz; v++) {
        long long val = st[v].occ * 1LL * st[v].len;
        if (val > bestVal) {
            bestVal = val;
            bestState = v;
        }
    }

    int L = st[bestState].len;
    int endPos = st[bestState].first_pos;
    int startPos = endPos - L + 1;

    cout << bestVal << "\n";
    cout << L << "\n";
    for (int i = startPos; i <= endPos; i++) {
        cout << (a[i] + 1) << " ";
    }
    cout << "\n";
    return 0;
}
