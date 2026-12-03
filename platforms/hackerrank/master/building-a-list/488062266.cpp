#include <bits/stdc++.h>
using namespace std;

vector<string> solve(string s) {
    sort(s.begin(), s.end());
    int n = (int)s.size();
    vector<string> combinations;
    for (int mask = 1; mask < (1 << n); ++mask) {
        string current;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) current.push_back(s[i]);
        }
        combinations.push_back(current);
    }
    sort(combinations.begin(), combinations.end());
    return combinations;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        vector<string> result = solve(s);
        for (size_t i = 0; i < result.size(); ++i) {
            cout << result[i] << '\n';
        }
    }
    return 0;
}
