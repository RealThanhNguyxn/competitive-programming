#include <bits/stdc++.h>
using namespace std;

static inline bool isOpen(char c) { return c == '(' || c == '['; }
static inline bool isClose(char c) { return c == ')' || c == ']'; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        string s;
        cin >> n >> s;

        vector<int> stay(n, 0);

        auto delete_cbs = [&](char open_ch, char close_ch) {
            vector<int> st;
            st.reserve(n);
            for (int i = 0; i < n; i++) {
                if (s[i] == open_ch) {
                    st.push_back(i);
                } else if (s[i] == close_ch) {
                    if (!st.empty()) st.pop_back();
                    else stay[i] = 1; // unmatched close
                }
            }
            // remaining opens are unmatched
            for (int idx : st) stay[idx] = 1;
        };

        delete_cbs('(', ')');
        delete_cbs('[', ']');

        int cnt_open = 0, cnt_close = 0;
        int extra = 1;          // may become 0
        int last_open = 0;

        for (int i = 0; i < n; i++) {
            if (!stay[i]) continue;
            if (isOpen(s[i])) {
                cnt_open++;
                last_open = 1;
            } else { // close
                cnt_close++;
                if (last_open) extra = 0;
                last_open = 0;
            }
        }

        if (cnt_open % 2 == 0 || cnt_close % 2 == 0) extra = 0;

        int ans = extra + (cnt_open + cnt_close) / 2;
        cout << ans << "\n";
    }
    return 0;
}