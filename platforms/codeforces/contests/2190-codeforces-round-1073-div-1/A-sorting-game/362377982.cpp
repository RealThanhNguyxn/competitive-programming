#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        string s;
        cin >> s;

        string sorted = s;
        sort(sorted.begin(), sorted.end()); // binary => becomes 000..111

        if (s == sorted) {
            cout << "Bob\n";
            continue;
        }

        vector<int> idx;
        for (int i = 0; i < n; i++) {
            if (s[i] != sorted[i]) idx.push_back(i + 1); // 1-based
        }

        cout << "Alice\n";
        cout << idx.size() << "\n";
        for (int i = 0; i < (int)idx.size(); i++) {
            cout << idx[i] << (i + 1 == (int)idx.size() ? '\n' : ' ');
        }
    }
    return 0;
}
