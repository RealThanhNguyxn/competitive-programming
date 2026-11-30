#include <bits/stdc++.h>
using namespace std;

int count_adjacent_pairs(const string &s) {
    int cnt = 0;
    for (int i = 0; i + 1 < (int)s.size(); i++) {
        if (s[i] == '(' && s[i + 1] == ')') cnt++;
    }
    return cnt;
}

int count_outer_layers(const string &s) {
    int n = (int)s.size();
    vector<int> match(n, -1);
    stack<int> st;

    for (int i = 0; i < n; i++) {
        if (s[i] == '(') {
            st.push(i);
        } else {
            int j = st.top();
            st.pop();
            match[j] = i;
        }
    }

    int l = 0, r = n - 1, cnt = 0;
    while (l < n && r >= 0 && match[l] == r) {
        cnt++;
        l++;
        r--;
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc;
    cin >> tc;
    while (tc--) {
        int n;
        string s, t;
        cin >> n >> s >> t;

        bool ok =
            count_adjacent_pairs(s) == count_adjacent_pairs(t) &&
            count_outer_layers(s) == count_outer_layers(t);

        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}